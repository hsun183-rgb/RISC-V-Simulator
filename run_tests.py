"""Run the existing repository fixtures without changing their files.

python run_tests.py --exe ./simulator.exe --tests ./riscv_own_tests
Add --optional to include test16 (nonzero exit, empty stdout).
Add --strict-newlines to compare stdout bytes including CRLF versus LF.
"""
import argparse
from pathlib import Path
import subprocess
import tempfile


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--exe', required=True, type=Path)
    parser.add_argument('--tests', type=Path, default=Path('riscv_own_tests'))
    parser.add_argument('--optional', action='store_true')
    parser.add_argument('--strict-newlines', action='store_true')
    parser.add_argument('--timeout', type=float, default=30)
    args = parser.parse_args()
    exe = args.exe.resolve()
    root = args.tests.resolve()
    if not exe.is_file():
        parser.error(f'executable not found: {exe}')
    folders = sorted(p for p in root.glob('test*') if p.is_dir())
    if not folders:
        parser.error(f'no test directories: {root}')
    failures = 0
    total = 0
    for folder in folders:
        optional = folder.name == 'test16_over_limit_optional'
        if optional and not args.optional:
            continue
        total += 1
        errors = []
        try:
            text = folder / 'text.bin'
            data = folder / 'data.bin'
            for path in (text, data):
                if not path.is_file():
                    raise FileNotFoundError(path)
            expected_stdout = (folder / 'expected_stdout.txt').read_bytes()
            with tempfile.TemporaryDirectory(prefix='riscv_test_') as work:
                output = Path(work) / 'data.out'
                # Detect failure to create/overwrite/truncate output.
                output.write_bytes(b'\xA5' * 1100)
                result = subprocess.run([str(exe), str(text), str(data)],
                                        cwd=work, capture_output=True, timeout=args.timeout)
                if (result.returncode == 0) == optional:
                    errors.append(f'unexpected exit code {result.returncode}')
                actual_stdout = result.stdout
                if not args.strict_newlines:
                    actual_stdout = actual_stdout.replace(b'\r\n', b'\n')
                    expected_stdout = expected_stdout.replace(b'\r\n', b'\n')
                if actual_stdout != expected_stdout:
                    errors.append(f'stdout mismatch: {result.stdout!r}')
                if not optional:
                    expected = (folder / 'expected_data.out').read_bytes()
                    actual = output.read_bytes()
                    if len(expected) != 1024:
                        errors.append('invalid expected_data.out size')
                    if actual != expected:
                        mismatch = next((i for i, (a, b) in enumerate(zip(actual, expected))
                                         if a != b), None)
                        errors.append(f'data.out mismatch: size={len(actual)}, first offset={mismatch}')
                if errors and result.stderr:
                    errors.append('stderr: ' + result.stderr.decode('utf-8', errors='replace').strip())
        except (OSError, subprocess.TimeoutExpired) as exc:
            errors.append(str(exc))
        failures += bool(errors)
        print(('FAIL ' if errors else 'PASS ') + folder.name)
        for error in errors:
            print('  ' + error)
    print(f'{total - failures}/{total} passed')
    return 1 if failures else 0


if __name__ == '__main__':
    raise SystemExit(main())
