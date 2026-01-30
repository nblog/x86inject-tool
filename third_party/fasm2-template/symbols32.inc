
namespace imports
	namespace kernel32
		org 7ffe0000h
		LoadLibraryW:
			dd $
		LoadLibraryA:
			dd $+4
	end namespace

	namespace user32
		org 7fff0000h
		FindWindowW:
			dd $
		FindWindowA:
			dd $+4
	end namespace

	dd 0
end namespace