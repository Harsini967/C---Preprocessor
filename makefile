#single line comment
#target:dependency object files(.o)
#<tab space>    command to get the target from -o files
#target.o:target.c
#<tab space>    command to get .o file from .c file
 exe:preprocessor.o comment_removal.o file_inclusion.o macro_handler.o
           cc preprocessor.o comment_removal.o file_inclusion.o macro_handler.o -o exe
 preprocessor.o:preprocessor.c comment_removal.h file_inclusion.h macro_handler.h
           cc -c preprocessor.c
 comment_removal.o:comment_removal.c comment_removal.h
          cc -c comment_removal.c
 file_inclusion.o:file_inclusion.c file_inclusion.h
          cc -c file_inclusion.c
 macro_handler.o:macro_handler.c macro_handler.h
          cc -c macro_handler.c
 clear:
          @echo "cleaning up..."
          @rm -rv *.o 

