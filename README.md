# LogLens

A small command-line tool that reads Nginx/Apache access logs and prints stats.

## Build

```bash
cmake -B build
cmake --build build
```

## Usage

```bash
./build/loglens access.log                          # stats summary
./build/loglens access.log --status 500             # only status 500
./build/loglens access.log --from 10:00 --to 11:00  # time range
./build/loglens access.log --search "login"         # lines containing "login"
```

## Test data

```bash
python3 scripts/generate_logs.py --lines 10000 > access.log
```

## Tests

```bash
cd build && ctest
```
