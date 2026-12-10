// Mundo.cpp: implementation of the CMundo class.
//
//////////////////////////////////////////////////////////////////////
#include <fstream>
#include "MundoServidor.h"
#include "glut.h"
#include <fcntl.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <unistd.h>

#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#include <sys/types.h>
#include <cstdio>
#include <cerrno>

#include <pthread.h>
#include <errno.h>

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
void* hilo_comandos(void* d)
{
CMundo* p=(CMundo*) d;
p->RecibeComandosJugador();
return NULL;
}


CMundo::CMundo()
{
	Init();
	fd=-1;
}

CMundo::~CMundo()
{
if(hilo_creado)
{
pthread_cancel(thid1);
pthread_join(thid1,NULL);
}
if(fd_teclas!=-1)
close(fd_teclas);
	if (fd<0){
		close(fd);
	}
	if(fd_fifo !=-1)
{
close(fd_fifo);
}
unlink("/tmp/fifo_tenis");
}

void CMundo::InitGL()
{
	//Habilitamos las luces, la renderizacion y el color de los materiales
	glEnable(GL_LIGHT0);
	glEnable(GL_LIGHTING);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_COLOR_MATERIAL);
	
	glMatrixMode(GL_PROJECTION);
	gluPerspective( 40.0, 800/600.0f, 0.1, 150);
}

void print(char *mensaje, int x, int y, float r, float g, float b)
{
	glDisable (GL_LIGHTING);

	glMatrixMode(GL_TEXTURE);
	glPushMatrix();
	glLoadIdentity();

	glMatrixMode(GL_PROJECTION);
	glPushMatrix();
	glLoadIdentity();
	gluOrtho2D(0, glutGet(GLUT_WINDOW_WIDTH), 0, glutGet(GLUT_WINDOW_HEIGHT) );

	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	glLoadIdentity();

	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	glDisable(GL_DEPTH_TEST);
	glDisable(GL_BLEND);
	glColor3f(r,g,b);
	glRasterPos3f(x, glutGet(GLUT_WINDOW_HEIGHT)-18-y, 0);
	int len = strlen (mensaje );
	for (int i = 0; i < len; i++) 
		glutBitmapCharacter (GLUT_BITMAP_HELVETICA_18, mensaje[i] );
		
	glMatrixMode(GL_TEXTURE);
	glPopMatrix();

	glMatrixMode(GL_PROJECTION);
	glPopMatrix();

	glMatrixMode(GL_MODELVIEW);
	glPopMatrix();

	glEnable( GL_DEPTH_TEST );
}
void CMundo::OnDraw()
{
	//Borrado de la pantalla	
   	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	//Para definir el punto de vista
	glMatrixMode(GL_MODELVIEW);	
	glLoadIdentity();
	
	gluLookAt(0.0, 0, 17,  // posicion del ojo
		0.0, 0.0, 0.0,      // hacia que punto mira  (0,0,0) 
		0.0, 1.0, 0.0);      // definimos hacia arriba (eje Y)    

	/////////////////
	///////////
	//		AQUI EMPIEZA MI DIBUJO
	char cad[100];
	sprintf(cad,"Jugador1: %d",puntos1);
	print(cad,10,0,1,1,1);
	sprintf(cad,"Jugador2: %d",puntos2);
	print(cad,650,0,1,1,1);
	int i;
	for(i=0;i<paredes.size();i++)
		paredes[i].Dibuja();

	fondo_izq.Dibuja();
	fondo_dcho.Dibuja();
	jugador1.Dibuja();
	jugador2.Dibuja();
	esfera.Dibuja();

	/////////////////
	///////////
	//		AQUI TERMINA MI DIBUJO
	////////////////////////////

	//Al final, cambiar el buffer
	glutSwapBuffers();
}

void CMundo::OnTimer(int value)
{

std::lock_guard<std::mutex> bloqueo(mutex_jugadores);
datosCompartidos->esfera=this->esfera;
datosCompartidos->raqueta1=this->jugador1;

if (datosCompartidos->accion==1){
jugador1.velocidad.y=5.0f;
}
else if (datosCompartidos->accion==-1){
jugador1.velocidad.y=-5.0f;
}
else jugador1.velocidad.y=0.0f;



	
	jugador1.Mueve(0.025f);
	jugador2.Mueve(0.025f);
	esfera.Mueve(0.025f);
	int i;
	for(i=0;i<paredes.size();i++)
	{
		paredes[i].Rebota(esfera);
		paredes[i].Rebota(jugador1);
		paredes[i].Rebota(jugador2);
	}

	jugador1.Rebota(esfera);
	jugador2.Rebota(esfera);
	if(fondo_izq.Rebota(esfera))
	{
		esfera.centro.x=0;
		esfera.centro.y=rand()/(float)RAND_MAX;
		esfera.velocidad.x=2+2*rand()/(float)RAND_MAX;
		esfera.velocidad.y=2+2*rand()/(float)RAND_MAX;
		puntos2++;
		char mensaje[1024];
		sprintf(mensaje,"Jugador 2 marca 1 punto, lleva %d puntos .\n",puntos2);
		write(fd,mensaje,strlen(mensaje));
		//parte opcional par alimitar los puntos del jugador a 3
		if(puntos2 >=3){
		close(fd);
		fd=-1;		
		exit(0);//esto hace que salgamos de todo le programa no solo de la funcion ontimer
		}
	}

	if(fondo_dcho.Rebota(esfera))
	{
		esfera.centro.x=0;
		esfera.centro.y=rand()/(float)RAND_MAX;
		esfera.velocidad.x=-2-2*rand()/(float)RAND_MAX;
		esfera.velocidad.y=-2-2*rand()/(float)RAND_MAX;
		puntos1++;
		char mensaje[1024];
		sprintf(mensaje,"Jugador 1 marca 1punto, lleva %d puntos.\n",puntos1);
		write(fd,mensaje,strlen(mensaje));
		//parte opcional para limitar los puntos del jugador a 3
		if(puntos1>=3){
		close(fd);
		fd=-1;
		exit(0);
		}
	}
char cad[200]={};
sprintf(cad, "% %f %f %f %f %f %f %f %f %f %d %d, esfera.centro.x, esfera.centro.y, jugador1.x1, jugador1.y1,jugador1.x2, jugador1.y2, jugador2.x1, jugador2.y2, jugador2.x2, jugador2.y2, puntos1, puntos2");
if (fd_fifo!=-1)
{
write(fd_fifo, cad, sizeof(cad));
printf("ENVIADO: %s\n", cad);
}
}

void CMundo::OnKeyboardDown(unsigned char key, int x, int y)
{
	switch(key)
	{
//	case 'a':jugador1.velocidad.x=-1;break;
//	case 'd':jugador1.velocidad.x=1;break;
	case 's':jugador1.velocidad.y=-4;break;
	case 'w':jugador1.velocidad.y=4;break;
	case 'l':jugador2.velocidad.y=-4;break;
	case 'o':jugador2.velocidad.y=4;break;

	}
}

void CMundo::Init()
{

esfera.centro.x=0;
esfera.centro.y=0;
esfera.velocidad.x=4.0f;
esfera.velocidad.y=3.0f;
puntos1=0;
puntos2=0;

int fd=open("fichero_memoria", O_CREAT | O_RDWR, 0666);
if (fd==-1){
perror("Error al crear el fichero para memoria compartida");
return;
}
ftruncate(fd,sizeof(DatosMemCOmpartida));

void* ptr=mmap(NULL, sizeof(DatosMemCOmpartida), PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
if (ptr==MAP_FAILED){
perror("Error en mmap desde tenis");
close(fd);
return;
}

close(fd);

datosCompartidos=(DatosMemCOmpartida*) ptr;
datosCompartidos->accion=0;

Plano p;
//pared inferior
p.x1=-7; p.y1=-5;
p.x2=7; p.y2=-5;
paredes.push_back(p);
//pared superior
p.x1=-7; p.y1=5;
p.x2=7; p.y2=5;
paredes.push_back(p);
 fondo_izq.r=0;
fondo_izq.x1=-7; fondo_izq.y1=-5;
fondo_izq.x2=-7; fondo_izq.y2=5;

fondo_dcho.r=0;
fondo_dcho.x1=7; fondo_dcho.y1=-5;
fondo_dcho.x2=7; fondo_dcho.y2=5;

//a la izq
jugador1.g=0;
jugador1.x1=-6; jugador1.y1=-1;
jugador1.x2=-6; jugador1.y2=1;

//a la derecha
jugador2.g=0;
jugador2.x1=6; jugador2.y1=-1;
jugador2.x2=6; jugador2.y2=1;


if(mkfifo("/tmp/fifo_tenis", 0666)== -1 && errno !=EEXIST)
{
perror("Error al crear FIFO");
return;

}

fd_fifo=open("/tmp/fifo_tenis",O_WRONLY);

if (fd_fifo==-1)
{
perror("Error al abrir FIFO");
return;
}
if(pthread_create(&thid1,NULL, hilo_comandos,this)==0)
{
hilo_creado=true;
}
else
{
fprintf(stderr,"Error al crear el hilo\n");
}
}

void CMundo::RecibeComandosJugador()
{
while(fd_teclas==-1)
{
fd_teclas=open("/tmp/fifo_teclas", O_RDONLY);
if(fd_teclas==-1)
{
if(errno!=ENOENT && errno!=EINTR)
{
perror("Error al abrir FIFO de teclas");
return;
}
usleep(10000);
}
}
while(1)
{
char cad[2]={};
unsigned char key;
int n=read(fd_teclas,cad,1);
if(n==0)
break;
if(n==-1)
{
if(errno==EINTR)
continue;
break;
}
sscanf(cad,"%c",&key);
std::lock_guard<std::mutex> bloqueo(mutex_jugadores);
if(key=='s') jugador1.velocidad.y=-4;
if(key=='w') jugador1.velocidad.y=4;
if(key=='l') jugador2.velocidad.y=-4;
if(key=='o') jugador2.velocidad.y=4;
}
}

