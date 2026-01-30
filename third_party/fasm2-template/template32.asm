;format PE
;use32
;org 10000h

push strings.ff3a64f2
call dword [imports.kernel32.LoadLibraryW]
ret

include 'symbols32.inc'
include 'strings.inc'