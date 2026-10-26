# Generates fake Nginx access log lines for testing LogLens.
#
# Usage:
#   python3 scripts/generate_logs.py --lines 10000 > access.log

import argparse
import random

IPS = ["45.33.12.9", "10.0.0.4", "192.168.1.5", "172.16.0.20", "8.8.8.8",
       "203.0.113.7", "198.51.100.23", "10.0.0.15"]
PATHS = ["/api/login", "/home", "/api/search", "/about", "/api/cart",
         "/static/app.js", "/static/style.css", "/api/logout"]
METHODS = ["GET", "GET", "GET", "POST", "PUT", "DELETE"]
STATUSES = [200] * 90 + [301] * 2 + [404] * 3 + [403] * 1 + [500] * 3 + [503]
AGENTS = ["Mozilla/5.0", "curl/8.4.0", "Python-urllib/3.11"]


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--lines", type=int, default=10000)
    parser.add_argument("--bad", type=int, default=3,
                        help="number of broken lines to mix in")
    args = parser.parse_args()

    bad_positions = set(random.sample(range(args.lines), min(args.bad, args.lines)))

    for i in range(args.lines):
        if i in bad_positions:
            print("this is a broken line")
            continue

        # Spread the lines over a few hours of one day.
        seconds = int(i * (4 * 3600) / max(args.lines, 1))
        hour = 10 + seconds // 3600
        minute = (seconds // 60) % 60
        second = seconds % 60

        print('%s - - [28/Nov/2026:%02d:%02d:%02d +0530] "%s %s HTTP/1.1" %d %d "-" "%s"' % (
            random.choice(IPS), hour, minute, second,
            random.choice(METHODS), random.choice(PATHS),
            random.choice(STATUSES), random.randint(100, 5000),
            random.choice(AGENTS)))


if __name__ == "__main__":
    main()
