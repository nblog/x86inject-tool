;format PE64
;use64
;org 10000h

sub rsp, 0x20
mov rcx, strings.ff3a64f2
call qword [imports.kernel32.LoadLibraryW]
add rsp, 0x20
ret

include 'symbols64.inc'
include 'strings.inc'