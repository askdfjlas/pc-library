from collections import defaultdict
from pathlib import Path
from typing import Optional
import pyperclip
import sys


DIRECTIVES_TO_IGNORE = {'#ifndef', '#endif'}
library_root_path = Path(__file__).resolve().parent


def read_lines(filepath: str):
    with open(filepath) as f:
        yield from f


def contains_subsequence(s: str, sub: str):
    s_ptr = 0

    for c in sub:
        while s_ptr < len(s) and s[s_ptr] != c: s_ptr += 1
        if s_ptr == len(s): return False
        s_ptr += 1

    return True


def is_user_library_dependency(dependency: str):
    return dependency.endswith('.hpp')


def find_user_library_from_line(line: str) -> Optional[str]:
    if not line.startswith('#include'):
        return None

    if contains_subsequence(line, '<>'):
        return None

    if line.count('"') != 2:
        raise RuntimeError(f'Unexpected line `{line.rstrip()}`')

    _p, dependency, _s = line.split('"')

    return dependency if is_user_library_dependency(dependency) else None


def get_user_library_dependencies(filepath: str) -> list[str]:
    maybe_dependencies = [find_user_library_from_line(line) for line in read_lines(filepath)]
    return [d for d in maybe_dependencies if d is not None]


def compute_dependency_order(original_filepath: str):
    visited_state_by_filepath = defaultdict(int)
    order = []

    def toposort(current_filepath: str):
        visited_state_by_filepath[current_filepath] = 1

        for dependency in get_user_library_dependencies(current_filepath):
            filepath = f'{library_root_path}/{dependency}'
            match visited_state_by_filepath[filepath]:
                case 0:
                    toposort(filepath)
                case 1:
                    raise RuntimeError('There is a dependency cycle somewhere')
                case 2:
                    pass

        order.append(current_filepath)
        visited_state_by_filepath[current_filepath] = 2

    toposort(original_filepath)

    return order


def main(original_filepath: str):
    final_lines = []

    def line_should_be_included(line: str):
        if find_user_library_from_line(line) is not None:
            return False

        if any(line.startswith(directive) for directive in DIRECTIVES_TO_IGNORE):
            return False

        if line.startswith('#define') and line.rstrip().endswith('_HPP'):
            return False

        return True

    for filepath in compute_dependency_order(original_filepath):
        for line in read_lines(filepath):
            if not line_should_be_included(line):
                continue

            if line == '\n' and (len(final_lines) == 0 or final_lines[-1] == '\n'):
                continue

            final_lines.append(line)

    pyperclip.copy(''.join(final_lines))
    print('Result copied to clipboard')


if __name__ == '__main__':
    original_filepath = str(Path(sys.argv[1]).resolve())
    main(original_filepath)
