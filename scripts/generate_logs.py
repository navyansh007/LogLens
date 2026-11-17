# Generates fake Nginx access log lines for testing LogLens.
#
# Usage:
#   python3 scripts/generate_logs.py --lines 10000 > access.log
#   python3 scripts/generate_logs.py --lines 10000000 --seed 1 > big.log

import argparse
import math
import random
import sys

IPS = ["45.33.12.9", "10.0.0.4", "192.168.1.5", "172.16.0.20", "8.8.8.8",
       "203.0.113.7", "198.51.100.23", "10.0.0.15"]
PATHS = ["/api/login", "/home", "/api/search", "/about", "/api/cart",
         "/static/app.js", "/static/style.css", "/api/logout"]
METHODS = ["GET", "GET", "GET", "POST", "PUT", "DELETE"]
STATUSES = [200] * 90 + [301] * 2 + [404] * 3 + [403] * 1 + [500] * 3 + [503]
AGENTS = ["Mozilla/5.0", "curl/8.4.0", "Python-urllib/3.11"]

MINUTES = 4 * 60

# Lines are written in batches, which is much faster than one print per line.
BATCH = 10000


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--lines", type=int, default=10000)
    parser.add_argument("--bad", type=int, default=3,
                        help="number of broken lines to mix in")
    parser.add_argument("--seed", type=int, default=None,
                        help="random seed, so the same file can be made again")
    args = parser.parse_args()

    rng = random.Random(args.seed)
    bad_positions = set(rng.sample(range(args.lines), min(args.bad, args.lines)))

    # Traffic goes up and down, with a spike around 12:30.
    weights = []
    for m in range(MINUTES):
        weight = 1.0 + 0.5 * math.sin(m / 20.0) + rng.random() * 0.3
        if 150 <= m < 165:
            weight += 3.0
        weights.append(weight)
    total_weight = sum(weights)

    minute_of_line = []
    for m in range(MINUTES):
        minute_of_line += [m] * int(args.lines * weights[m] / total_weight)
    while len(minute_of_line) < args.lines:
        minute_of_line.append(len(minute_of_line) % MINUTES)
    minute_of_line.sort()

    out = sys.stdout
    batch = []
    for i in range(args.lines):
        if i in bad_positions:
            batch.append("this is a broken line\n")
        else:
            m = minute_of_line[i]
            hour = 10 + m // 60
            minute = m % 60
            second = rng.randint(0, 59)

            batch.append('%s - - [28/Nov/2026:%02d:%02d:%02d +0530] "%s %s HTTP/1.1" %d %d "-" "%s"\n' % (
                rng.choice(IPS), hour, minute, second,
                rng.choice(METHODS), rng.choice(PATHS),
                rng.choice(STATUSES), rng.randint(100, 5000),
                rng.choice(AGENTS)))

        if len(batch) >= BATCH:
            out.write("".join(batch))
            batch = []
    out.write("".join(batch))


if __name__ == "__main__":
    main()
