#!/bin/bash

OUTDIR=out/
# rm -rf ${OUTDIR}
cmake . -B $OUTDIR -G Ninja
cmake --build  $OUTDIR
