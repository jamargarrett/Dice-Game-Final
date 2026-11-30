; ==========================================================
; callie.inc
; Author: Callie Russell
; Game play: dice rolling, results, money, game menu, save
; ==========================================================

.data
die1Msg   BYTE "   Die #1: ", 0
die2Msg   BYTE "   Die #2: ", 0
totalMsg  BYTE "   TOTAL: ", 0

winMsg    BYTE "Winner!! New Total: $", 0
loseMsg   BYTE "Sorry, you lose!! New Total: $", 0

die1      DWORD ?          ; first die
die2      DWORD ?          ; second die
total     DWORD ?          ; die1 + die2
money     SDWORD 0         ; player's money (Jamar sets to 100 or loads it)

.code
; ----------------------------------------------------------
; PlayRoll
; Rolls both dice, prints them, and stores the sum in total
; ----------------------------------------------------------
PlayRoll PROC
    ; roll die #1
    call RollDie
    mov  die1, eax
    mov  edx, OFFSET die1Msg
    call WriteString
    call WriteDec

    ; roll die #2
    call RollDie
    mov  die2, eax
    mov  edx, OFFSET die2Msg
    call WriteString
    call WriteDec

    ; add them up
    mov  eax, die1
    add  eax, die2
    mov  total, eax
    mov  edx, OFFSET totalMsg
    call WriteString
    call WriteDec
    call Crlf

    ret
PlayRoll ENDP

; ----------------------------------------------------------
; RollDie
; Gives back a random number 1-6 in EAX
; ----------------------------------------------------------
RollDie PROC
    mov  eax, 6
    call RandomRange
    inc  eax               ; add 1 so it's 1 to 6
    ret
RollDie ENDP
