#!/usr/bin/env bash
threshold=$1; usage=$(df -P / | awk 'NR==2 {gsub(/%/,"",$5); print $5}')
echo "Disk usage: $usage% (threshold: $threshold%)"
((usage > threshold)) && echo "ALERT: disk usage exceeds threshold" || echo "Disk usage is within threshold"
