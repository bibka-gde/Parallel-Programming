/*
 * The Mandelbrot calculation in this file is adapted from the sequential
 * renderer distributed with Stanford CS149 Assignment 1. The Stanford
 * starter implementation notes that its example code was modified from
 * code originally provided by Intel; the original Intel copyright and
 * redistribution notice are reproduced here.
 *
 * Copyright (c) 2010-2011, Intel Corporation
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are
 * met:
 *
 * 1. Redistributions of source code must retain the above copyright notice,
 *    this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. Neither the name of Intel Corporation nor the names of its contributors
 *    may be used to endorse or promote products derived from this software
 *    without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 */

#include "mandelbrot.h"

static inline int mandel(float cRe, float cIm, int maxIterations) {
    float zRe = cRe;
    float zIm = cIm;

    int iteration = 0;
    for (; iteration < maxIterations; ++iteration) {
        if (zRe * zRe + zIm * zIm > 4.0f) {
            break;
        }

        const float newRe = zRe * zRe - zIm * zIm;
        const float newIm = 2.0f * zRe * zIm;
        zRe = cRe + newRe;
        zIm = cIm + newIm;
    }

    return iteration;
}

void mandelbrotSerial(float x0, float y0, float x1, float y1,
                      int width, int height,
                      int startRow, int totalRows,
                      int maxIterations, int output[]) {
    const float dx = (x1 - x0) / static_cast<float>(width);
    const float dy = (y1 - y0) / static_cast<float>(height);
    const int endRow = startRow + totalRows;

    for (int row = startRow; row < endRow; ++row) {
        for (int column = 0; column < width; ++column) {
            const float x = x0 + column * dx;
            const float y = y0 + row * dy;
            output[row * width + column] = mandel(x, y, maxIterations);
        }
    }
}
