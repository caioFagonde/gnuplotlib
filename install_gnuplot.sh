#!/bin/bash
if [ "$1" = "hello" ]; then
	echo "Matches hello"
elif [ -z "$1" ]; then
	echo "Argument is empty"
else
	echo "No match"
fi

if command -v gnuplot >/dev/null 2>&1; then
  echo "Gnuplot already installed"
  exit 0
else
  echo "Gnuplot not installed, fetching and installing to local path"
fi

echo "Downloading"

# Downloading stable tarball
curl -L "https://downloads.sourceforge.net/project/gnuplot/gnuplot/6.0.2/gnuplot-6.0.2.tar.gz" | tar -zxf -
cd gnuplot-6.0.2

./prepare

./configure --prefix=$HOME/.local --without-qt # Only for current user
make clean
make -j$(nproc)
sudo make install

if command -v gnuplot >/dev/null 2>&1; then
  echo "Gnuplot successfully installed"
  exit 0
else
  echo "Gnuplot installation failed"
fi

