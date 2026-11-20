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
./build/loglens access.log --top 10                 # show the top 10 endpoints and IPs
./build/loglens --help                              # list every option
```

Filters can be combined, for example `--status 500 --from 10:00 --to 11:00`.

Example output:

```
File: access.log  (10,000 lines, 3 bad, parsed in 0.01s)
Matched lines:  9,997
Status codes:   2xx 89.9%   3xx 2.0%   4xx 4.1%   5xx 3.9%
Top endpoints:  /api/search (1,295)  /home (1,278)  /static/app.js (1,260)
Top IPs:        45.33.12.9 (1,303)  10.0.0.15 (1,289)  172.16.0.20 (1,262)
Busiest minute: 10:00 (42 requests)
```

## Test data

```bash
python3 scripts/generate_logs.py --lines 10000 > access.log
```

## Dashboard

```bash
./build/loglens access.log --ui
./build/loglens access.log --status 500 --ui   # filters work here too
```

| Key | What it does |
|---|---|
| `/` | search, the stats update while you type |
| `Enter` / `Esc` | stop typing in the search box |
| `↑` `↓` `PgUp` `PgDn` `Home` `End` | scroll the lines |
| `q` | quit |

The dashboard keeps the matching lines in memory, so it is best for files up to a few million lines.

## Speed

10 million lines (961 MB), Apple M2, Release build, file already in the page cache.

| Version | `--status 500` | `--top 10` |
|---|---|---|
| `getline` + `std::string` | 2.02 s | 2.41 s |
| `string_view` parser | 1.71 s | 1.65 s |
| 1 MB chunks + arrays | 1.18 s | 1.60 s |
| `memchr` for newlines | 0.91 s | 1.38 s |

```bash
python3 scripts/generate_logs.py --lines 10000000 --seed 1 > big.log
scripts/bench.sh big.log
```

## Tests

```bash
cd build && ctest
```
