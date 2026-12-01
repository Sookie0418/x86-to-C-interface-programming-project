# x86-to-C-interface-programming-project
**Name:** Chuanico, Josh Will M. 
**ID:** 12411132
**Section:** LBYARCH S30E A.Y. 2026-2027

**Demo Drive Link:** https://drive.google.com/file/d/1EFbSi2gTh8dWP3-aqD-jiKXeO35EfuKj/view?usp=drive_link

## Build and Compile
nasm -f win64 imgCvtGrayIntToDouble.asm -o imgCvtGrayIntToDouble.o
gcc -O2 -Wall main.c imgCvtGrayIntToDouble.o -o prog.exe

## Run Instructions
* Manual input: `prog.exe`
* Random generation (for testing large sizes): `prog.exe r [height] [width]`
  * Example: `prog.exe r 100 100`

## Execution Time & Performance Analysis
Tests were run using random pixel values across 30 iterations to get the average execution time.

| Image Size | Total Pixels | Average Execution Time (ms) |
| :--- | :--- | :--- |
| 10 x 10 | 100 | 0.000140 ms |
| 100 x 100 | 10,000 | 0.013003 ms |
| 1000 x 1000 | 1,000,000 | 2.764543 ms |

**Performance Analysis:** 
The execution time scales almost perfectly linearly with the number of pixels. The scalar SIMD instructions (cvtsi2sd and divsd) process the pixels efficiently one by one. As the image size increases from 10,000 to 1,000,000 pixels (a 100x increase), the execution time increases from approximately 0.013 ms to 2.76 ms (a ~212x increase). The slight multiplier is due to L1/L2 cache misses when processing the massive 1,000,000-element arrays, which is expected behavior for memory-bound operations.

## Correctness Check
The C program includes a built-in correctness check that compares the assembly output against the C equivalent (`input[i] / 255.0`). It prints "Correctness check: PASS" for all test sizes.

## Sample Output (Manual Input)
Enter height and width: 3 4

Enter 12 pixel values:

```
64 89 114 84
140 166 191 84
216 242 38 84
```

Average over 30 runs: 0.000067 ms (0.000006 ms/pixel)

Correctness check: PASS

Output:

```
0.2510 0.3490 0.4471 0.3294
0.5490 0.6510 0.7490 0.3294
0.8471 0.9490 0.1490 0.3294
```
