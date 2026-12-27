#!/usr/bin/env bash
start=$(date -d "$1" +%Y%m); end=$(date -d "$2" +%Y%m)
sy=${start:0:4}; sm=${start:4:2}; ey=${end:0:4}; em=${end:4:2}
echo "Months between dates = $(( (10#$ey-10#$sy)*12 + 10#$em-10#$sm ))"
