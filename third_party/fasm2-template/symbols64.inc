
namespace imports
	namespace kernel32
		org 7ffe0000h
		LoadLibraryW:
			dq $
		LoadLibraryA:
			dq $+8
	end namespace

	namespace user32
		org 7fff0000h
		FindWindowW:
			dq $
		FindWindowA:
			dq $+4
	end namespace

	dq 0
end namespace