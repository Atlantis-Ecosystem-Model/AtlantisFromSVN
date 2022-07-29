#!/bin/sh
aclocal
autoheader
autoconf
automake -a
autoreconf -fvi
chmod +x configure
./configure
make
make install
