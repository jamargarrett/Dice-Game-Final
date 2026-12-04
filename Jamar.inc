.data
mainmenu  BYTE "1-New Game / 2-Load Game / 3-Quit",0
prompt    BYTE "Enter Choice: ",0
enterName BYTE "Enter your name: ",0

choice DWORD ?
fileHandle DWORD ?
bytesRead DWORD ?
noSaveMsg BYTE "Cannot find saved game!",0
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
    mov edx,OFFSET prompt
    call WriteString

    call ReadInt
    mov choice,eax

    cmp choice, 1
    je NewGame
    cmp choice, 2
    je LoadGame
    cmp choice, 3
    je EndGame

    jmp Mainmenu

NewGame:
    mov edx, OFFSET enterName
    call WriteString

    mov edx,OFFSET playerName
    mov ecx,SIZEOF playerName
    call ReadString
    
    mov money, 100

    call GameMenu

    jmp Mainmenu
LoadGame: 
    mov edx, OFFSET enterName
    call WriteString
    mov edx, OFFSET playerName
    mov ecx, SIZEOF playerName
    call ReadString

    ; Build filename
    mov esi, OFFSET playerName
    mov edi, OFFSET filename
    
    CopyName:
    mov al, [esi]
    mov [edi], al

    ; Open existing save file
    INVOKE CreateFile, ADDR filename, GENERIC_READ, 0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0

    mov fileHandle, eax

    call GameMenu
    jmp Mainmenu
EndGame:
    call Crlf
    mov eax, lightGray
    call SetTextColor
    call WaitMsg
    exit

main ENDP


