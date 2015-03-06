#!/usr/bin/sh

find ../ -name 'results.tar.gz' -print | xargs -0 -I % sh -c 'cp % ./;tar -xvf results.tar.gz;rm results.tar.gz'

tar -czvf Packages.tar.gz Packages

