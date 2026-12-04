INCLUDE Irvine32.inc

.data
die1Msg   BYTE "   Die #1: ", 0
die2Msg   BYTE "   Die #2: ", 0
totalMsg  BYTE "   TOTAL: ", 0

winMsg    BYTE "Winner!! New Total: $", 0
loseMsg   BYTE "Sorry, you lose!! New Total: $", 0

pMsg      BYTE "PUSH!!",0
brokeMsg  BYTE "You're Broke!",0
mainmenu  BYTE "1-New Game / 2-Load Game / 3-Quit",0
gmenu     BYTE "1-Roll Dice / 2-Save Game",0
prompt    BYTE "Enter Choice: ",0
enterName BYTE "Enter your name: ",0


die1      DWORD ?          
die2      DWORD ?          
total     DWORD ?          

money DWORD 100
choice DWORD ?
fileHandle DWORD ?
betAmount DWORD 10
playerName BYTE 30 DUP(0)
filename BYTE 40 DUP(0)


.code
main PROC
    call Randomize
Mainmenu:
    call Crlf
    mov edx,OFFSET mainmenu
    call WriteString
    call Crlf
    mov edx,OFFSET pronpt
    call WriteString

    call ReadInt
    mov choice,eax

    cmp choice, 1
    je NewGame
    cmp choice, 2
    je LoadGame
    cmp choice, 3
    je EndGame

    jmp MainMenu

NewGame:
    mov edx, OFFSET enterName
    call WriteString

    mov edx,OFFSET playerName
    mov ecx,SIZEOF playerName
    call ReadString

    mov money,100

    jmp GameMenu
LoadGame: ;placeholder for now 
    jmp GameMenu
GameMenu:
    call Crlf
    mov edx,OFFSET gmenu
    call WriteString

    call Crlf

    mov edx,OFFSET prompt
    call WriteString

    call ReadInt
    mov choice,eax

    cmp choice,1
    je RollDice

    cmp choice,2
    je SaveGame

    jmp GameMenu

RollDice:
    call PlayRoll

    cmp total,7
    je Winner

    cmp total,11
    je Winner

    cmp total,2
    je LoseGame

    cmp total,12
    je LoseGame

    jmp Push

Winner: 
    add money,10

    mov eax,green
    call SetTextColor

    mov edx,OFFSET winMsg
    call WriteString

    mov eax,money
    call WriteDec

    call Crlf

    mov eax,lightgrey
    call SetTextColor

    jmp GameMenu
Loser:
    sub money,10

    mov eax,red
    call SetTextColor

    mov edx,OFFSET loseMsg
    call WriteString

    mov eax,money
    call WriteDec

    call Crlf

    cmp money,0
    jle Broke

    mov eax,lightgrey
    call SetTextColor

    jmp GameMenu
Push:

    mov edx,OFFSET pMsg
    call WriteString

    call Crlf

    jmp GameMenu
Broke: 
    mov edx,OFFSET brokeMsg
    call WriteString
    call Crlf
    jmp MainMenu
SaveGame:
;placeholder until file code is done
    jmp MainMenu
EndGame:
    call Crlf
    mov eax, lightGrey
    call WaitMsg
    exit
main ENDP

PlayRoll Proc
    mov eax,6
    call RandomRange
    inc eax
    mov die1,eax

    mov eax,6
    call RandomRange
    inc eax
    mov die2,eax

    mov eax,die1
    add eax,die2
    mov total,eax

    mov edx,OFFSET die1Msg
    call WriteString

    mov eax,die1
    call WriteDec
    call Crlf

    mov edx,OFFSET die2Msg
    call WriteString

    mov eax,die2
    call WriteDec
    call Crlf

    mov edx,OFFSET totalMsg
    call WriteString

    mov eax,total
    call WriteDec
    call Crlf

    ret

PlayRoll ENDP

END main
