#!/bin/sh
# Wine (WineHQ stable, with 32-bit support), msitools and a virtual display on a GitHub runner (Ubuntu 24.04).
# Extra arguments ($@) go to apt-get install, e.g. -o Dir::Cache::Archives=... so the downloaded packages are cached.
set -eu
sudo dpkg --add-architecture i386
sudo mkdir -pm755 /etc/apt/keyrings
sudo wget -qO /etc/apt/keyrings/winehq-archive.key https://dl.winehq.org/wine-builds/winehq.key
sudo wget -qNP /etc/apt/sources.list.d/ https://dl.winehq.org/wine-builds/ubuntu/dists/noble/winehq-noble.sources
sh tools/ci/apt_update.sh || { echo "no Ubuntu mirror is reachable" >&2; exit 1; }
sudo NEEDRESTART_SUSPEND=1 DEBIAN_FRONTEND=noninteractive apt-get install -y -qq --no-install-recommends "$@" \
  winehq-stable msitools xvfb >/dev/null
wine --version
