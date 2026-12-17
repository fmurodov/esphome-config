#!/bin/sh
# Writes a secrets.yaml with placeholder values for every !secret the configs use.
grep -ho '!secret [A-Za-z0-9_]*' ./*.yaml common/*.yaml | cut -d' ' -f2 | sort -u | while read -r k; do
  case "$k" in
    *latitude) v=52.0 ;;
    *longitude) v=4.0 ;;
    *ssid) v=ci ;;
    *url) v=http://example.com/ ;;
    *address|*ntp_server) v=2001:db8::1 ;;
    *) v=MDEyMzQ1Njc4OWFiY2RlZjAxMjM0NTY3ODlhYmNkZWY= ;;
  esac
  echo "$k: \"$v\""
done > secrets.yaml
