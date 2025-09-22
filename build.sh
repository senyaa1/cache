#!/bin/bash

OUTDIR=out/

cmake . -B $OUTDIR
cmake --build  $OUTDIR
