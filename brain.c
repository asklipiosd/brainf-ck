#include  <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include "ir.h"

void interpreteIr(list l) {
	size_t ptr = 0;
	uint8_t stack[30000] = {0};

	for (size_t i = 0; i < l.len; i++) {
		switch (l.buf[i].ins) {
		case INC: stack[ptr] += l.buf[i].am; break;
		case MOV: ptr += l.buf[i].am; break;
		case  OB: if (stack[ptr] == 0) i = l.buf[i].am; break;
		case  CB: if (stack[ptr] != 0) i = l.buf[i].am; break;
		case OUT: putc(stack[ptr], stdout); break;
		case INP: stack[ptr] = getc(stdin); break;
		}
	}
	free(l.buf);
	putc('\n', stdout);
}

void compileIr(list l) {
	printf(
	"data $tape = { z 30000 }\n"
	"\n"
	"\n"
	"export function w $main() {\n"
	"@start\n"
	"	%%pp =l alloc8 8\n"
	"	storel $tape, %%pp\n""	%%ptr0 =l copy $tape\n"
	);

	//for (size_t i = 0; i < l.len; i++) {
		//int am = l.buf[i].am;
		//switch (l.buf[i].ins) {
		//case INC: printf("%%past%zu =l loadub %%ptr%zu\n"
				 //"%%new%zu =l add %%past%zu, %i\n",
				  //i,i,i,i,am); break;
		//case MOV: printf("%%ptr%zu =l add %%ptr%zu, %i\n",
				 //i,i,am); break;
		//case  OB: printf(
				//"	%%thing%zu =w loadub %%ptr%zu\n"
				//"	%%cond%zu =l ceqw %%thing%zu, 0\n"
				//"	jnz %%cond%zu, @do%i, @do%zu\n"
				//"	@do%zu\n"
				//,i,i,i,i,i,am,i,i); break;
		//case  CB: printf(
				//"	%%thing%zu =w loadub %%ptr%zu\n"
				//"	%%cond%zu =l cnew %%thing%zu, 0\n"
				//"	jnz %%cond%zu, @do%i, @do%zu\n"
				//"	@do%zu\n"
				//,i,i,i,i,i,am,i,i); break;
		//case OUT: printf("%%val%zu =w loadub %%ptr%zu\ncall $putchar(w %%val%zu)\n",i,i,i); break;
		//case INP: printf("%%in%zu =w call $getchar()"
				//"storeb %%in%zu, %%ptr%zu",i,i,i); break;
		//}

for (size_t i = 0; i < l.len; i++) {
		int am = l.buf[i].am;
		switch (l.buf[i].ins) {
		case INC: printf(
				"	%%p%zu =l loadl %%pp\n"
				"	%%v%zu =w loadub %%p%zu\n"
				"	%%n%zu =w add %%v%zu, %i\n"
				"	storeb %%n%zu, %%p%zu\n",
				i,i,i,i,i,am,i,i); break;
		case MOV: printf(
				"	%%p%zu =l loadl %%pp\n"
				"	%%q%zu =l add %%p%zu, %i\n"
				"	storel %%q%zu, %%pp\n",
				i,i,i,am,i); break;
		case  OB: printf(
				"	%%p%zu =l loadl %%pp\n"
				"	%%v%zu =w loadub %%p%zu\n"
				"	jnz %%v%zu, @do%zu, @do%i\n"
				"@do%zu\n",
				i,i,i,i,i,am,i); break;
		case  CB: printf(
				"	%%p%zu =l loadl %%pp\n"
				"	%%v%zu =w loadub %%p%zu\n"
				"	jnz %%v%zu, @do%i, @do%zu\n"
				"@do%zu\n",
				i,i,i,i,am,i,i); break;
		case OUT: printf(
				"	%%p%zu =l loadl %%pp\n"
				"	%%v%zu =w loadub %%p%zu\n"
				"	call $putchar(w %%v%zu)\n",
				i,i,i,i); break;
		case INP: printf(
				"	%%p%zu =l loadl %%pp\n"
				"	%%v%zu =w call $getchar()\n"
				"	storeb %%v%zu, %%p%zu\n",
				i,i,i,i); break;
		}
	}
	printf("	ret 0\n"
	       "}");
	free(l.buf);
	putc('\n', stdout);
}

int main(int argc, char **argv) {
	if (argc != 2) {
		fprintf(stderr, "provide a file and a file only\n");
		return 1;
	}
	list ir = genIr(argv[1]);

	// interpreteIr(ir);
	compileIr(ir);
	return 0;
}
