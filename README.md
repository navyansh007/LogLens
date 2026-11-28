# LogLens

A fast command-line tool for Nginx/Apache access logs. It reads big log files, filters them by status code, time or text, and prints a stats summary or opens a terminal dashboard.

```
$ loglens access.log
File: access.log  (10,000 lines, 3 bad, parsed in 0.00s)
Matched lines:  9,997
Status codes:   2xx 90.1%   3xx 1.9%   4xx 4.1%   5xx 3.9%
Top endpoints:  /home (1,298)  /api/search (1,274)  /api/login (1,272)
Top IPs:        10.0.0.15 (1,281)  45.33.12.9 (1,276)  198.51.100.23 (1,271)
Busiest minute: 12:37 (150 requests)
```

## Demo

![LogLens dashboard](docs/demo.gif)

Full demo video: [docs/demo.mp4](docs/demo.mp4). Every terminal shot in it was recorded from a real session on Ubuntu 24.04.

## Features

- Reads the "combined" access log format used by Nginx and Apache
- Filters by status code, time range and text
- Shows status code groups, top endpoints, top IPs and the busiest minute
- Terminal dashboard with live search
- Broken lines are skipped and counted instead of crashing
- Parses about 1 GB in around a second

## Install

### One line install

Linux (x86_64, arm64) and macOS (Apple Silicon):

```bash
curl -fsSL https://raw.githubusercontent.com/navyansh007/LogLens/main/install.sh | sh
```

It downloads the latest release for your system, checks its checksum and puts `loglens` in `/usr/local/bin`. Set `INSTALL_DIR` to put it somewhere else:

```bash
curl -fsSL https://raw.githubusercontent.com/navyansh007/LogLens/main/install.sh | INSTALL_DIR=~/.local/bin sh
```

### Download

Prebuilt binaries are on the [Releases page](https://github.com/navyansh007/LogLens/releases):

```bash
tar -xzf loglens-linux-x86_64.tar.gz
./loglens --help
```

### Build from source

You need a C++17 compiler, CMake 3.14+ and git (CMake downloads FTXUI for the dashboard).

```bash
git clone https://github.com/navyansh007/LogLens.git
cd LogLens
cmake -B build
cmake --build build
./build/loglens --help
```

## Usage

```bash
loglens access.log                          # stats summary
loglens access.log --status 500             # only status 500
loglens access.log --from 10:00 --to 11:00  # time range
loglens access.log --search "login"         # lines containing "login"
loglens access.log --top 10                 # show the top 10 endpoints and IPs
loglens access.log --ui                     # open the dashboard
```

Filters can be combined, for example `--status 500 --from 10:00 --to 11:00`.

| Option | What it does |
|---|---|
| `--status CODE` | only lines with this status code |
| `--from HH:MM` | only lines at or after this time |
| `--to HH:MM` | only lines at or before this time |
| `--search TEXT` | only lines that contain TEXT |
| `--top N` | how many endpoints and IPs to show (default 3) |
| `--ui` | open the terminal dashboard |
| `-v`, `--version` | show the version |
| `-h`, `--help` | show help |

## Dashboard

```bash
loglens access.log --ui
loglens access.log --status 500 --ui   # filters work here too
```

| Key | What it does |
|---|---|
| `/` | search, the stats update while you type |
| `Enter` / `Esc` | stop typing in the search box |
| `↑` `↓` `PgUp` `PgDn` `Home` `End` | scroll the lines |
| `q` | quit |

The dashboard keeps the matching lines in memory, so it is best for files up to a few million lines.

## Test data

`scripts/generate_logs.py` makes fake logs with a few broken lines mixed in.

```bash
python3 scripts/generate_logs.py --lines 10000 > access.log
python3 scripts/generate_logs.py --lines 10000000 --seed 1 > big.log   # about 1 GB
```

## Speed

10 million lines (961 MB), Apple M2, Release build, file already in the page cache.

| Version | `--status 500` | `--top 10` |
|---|---|---|
| `getline` + `std::string` | 2.02 s | 2.41 s |
| `string_view` parser | 1.71 s | 1.65 s |
| 1 MB chunks + arrays | 1.18 s | 1.60 s |
| `memchr` for newlines | 0.91 s | 1.38 s |

### Compared with awk

Same 10 million line file, timed with `scripts/bench.sh` (macOS awk).

| Task | LogLens | awk |
|---|---|---|
| Count 500 errors | 1.0 s | 22.8 s |
| Top 10 IPs | 1.4 s | 27.8 s |

The awk commands are `awk '$9 == 500' big.log | wc -l` and `awk '{print $1}' big.log | sort | uniq -c | sort -rn | head -10`.

```bash
python3 scripts/generate_logs.py --lines 10000000 --seed 1 > big.log
scripts/bench.sh big.log
```

## Tests

```bash
cd build && ctest --output-on-failure
```

## Project layout

```
src/main.cpp      command-line flags
src/parser.cpp    turns a line into a LogEntry
src/reader.cpp    reads the file in 1 MB chunks
src/filter.cpp    status, time and text filters
src/stats.cpp     counters, top items and the summary
src/ui.cpp        FTXUI dashboard
tests/            unit tests
scripts/          log generator and benchmark
```

## License

MIT, see [LICENSE](LICENSE).
