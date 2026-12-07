#include <stdio.h>
#include <stdlib.h>

int main()
{
	//Definicion:
	FILE* base;
	FILE* ftemp;
	char* ingresoUsuario;
	int ch;
	
	//Inicializacion:
	base = fopen("lectura.txt","r+");
	ftemp = fopen("temporal.txt","w+");
	
	ch = 0;
	ingresoUsuario = malloc(sizeof(char));
	ingresoUsuario[0] = '\0';
	
	if (base == NULL){ 
		printf("No se pudo abrir el archivo indicado\n");
		return 1;
	}
	if (ftemp == NULL){ 
		printf("Error creando copia\n");
		return 1;
	}
	
	
	printf("Se abrio correctamente el archivo con un tamano: %d bytes\n", sizeof(base));
	printf("Ingrese lo que desea agregar al archivo de texto: ");
	
	//Lectura ingreso de usuario:
	int i = 0;
	while((ch = getchar()) != '\n')
	{
		ingresoUsuario = realloc(ingresoUsuario, (i+2)*sizeof(char));
		ingresoUsuario[i] = (char) ch; 
		i++;
	}
	ingresoUsuario[i+1] = '\0';
	
	ch=0;
	//Guardar copia del archivo a editar:
	while((ch = fgetc(base)) != EOF)
	{
		fprintf(ftemp, "%c", (char)ch);
	}
	
	//Escribo en archivo indicado:
	fseek(ftemp, 0,SEEK_SET);
	fseek(base, 0,SEEK_SET);
	ch=0;
	
	//Escribo lo que ingreso la persona:
	fprintf(base, "%s\n", ingresoUsuario);
	//Agrego lo que ya estaba antes en el archivo:
	while((ch = fgetc(ftemp)) != EOF)
	{
		fprintf(base,"%c", (char)ch);
	}
	
	
	
	//Muestra final:
	printf("ARCHIVO: \n");
	fseek(base, 0,SEEK_SET);
	ch=0;
	while((ch = fgetc(base)) != EOF)
	{
		printf("%c", (char)ch);
	}
	
	
	
	
	free(ingresoUsuario);
	remove("temporal.txt");
	fclose(base);
	
	return 0;
}
