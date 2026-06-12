#!/bin/bash
if [ -f "factura.pdf" ];then
    rm factura.pdf
fi

g++ -o app main.cc -lhpdf -lz

if [ -f "app" ];then
    ./app
fi