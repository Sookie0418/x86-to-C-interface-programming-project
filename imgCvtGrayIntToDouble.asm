; void imgCvtGrayIntToDouble(const uint8_t *input, double *output, size_t n)
; Windows x64 ABI:
;   rcx = input
;   rdx = output
;   r8  = n
section .data
    divisor dq 255.0

section .text
    global imgCvtGrayIntToDouble

imgCvtGrayIntToDouble:
    test r8, r8
    jz   .done

    xor  r9, r9                   ; r9 = loop index i = 0

.loop:
    movzx eax, byte [rcx + r9]    ; eax = input[i]
    cvtsi2sd xmm0, eax            ; xmm0 = (double) eax
    divsd xmm0, [rel divisor]     ; xmm0 /= 255.0
    movsd [rdx + r9*8], xmm0      ; output[i] = xmm0

    inc  r9
    cmp  r9, r8
    jb   .loop

.done:
    ret