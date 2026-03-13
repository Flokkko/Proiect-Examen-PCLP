/*#include<windows.h>*/
#include<GL/glut.h>
#include<stdio.h>
#include<string.h>
#include <time.h>


int selectedIndex;
int entriesPage = 0;
int sizeOfEntries = 16;
int sortingMode = 0;
FILE *registruAnimale;
FILE *calendarAnimale;
int lowerLimit = 0;

float dailyIntake;
float maximumDays;
float mancare;


void Error(int errorId){

	printf("%d", errorId);
}




void rect(float x1, float y1, float x2, float y2, float r, float g, float b){

	glBegin(GL_QUADS);
	glColor3f(r,g,b);

	glVertex2f(x1,y1);
	glVertex2f(x2,y1);
	glVertex2f(x2,y2);
	glVertex2f(x1,y2);

	glEnd();
}

void text(char *string, float x, float y, float r, float g, float b, int font){

	glColor3f(r,g,b);
	int len = (int)strlen(string);
	glRasterPos2f(x,y);

	switch(font){
	case 1:
		for(int i = 0; i<len; i++){
			glutBitmapCharacter(GLUT_BITMAP_HELVETICA_10, string[i]);
		}
		break;

	case 2:
			for(int i = 0; i<len; i++){
				glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, string[i]);
			}
			break;

	case 3:
			for(int i = 0; i<len; i++){
				glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, string[i]);
			}
			break;

	}

}

struct animal {

	char nume[32];
	char specie[32];
	float greutate; /*KG*/
	float mancare; /*KG*/
	float intakeMancare; /*cat procent din greutatea sa, animalul consuma pe zi*/


};

struct menuEntry {

	float x1,y1,x2,y2;
	int selected;
	struct animal contAnimal;

};

struct menuEntry menuEntries[100];

void swapEntries(int indx, int indx2){


	struct animal animalAux;

	strcpy(animalAux.nume, menuEntries[indx].contAnimal.nume);
	strcpy(menuEntries[indx].contAnimal.nume, menuEntries[indx2].contAnimal.nume);
	strcpy(menuEntries[indx2].contAnimal.nume, animalAux.nume);

	strcpy(animalAux.specie, menuEntries[indx].contAnimal.specie);
	strcpy(menuEntries[indx].contAnimal.specie, menuEntries[indx2].contAnimal.specie);
	strcpy(menuEntries[indx2].contAnimal.specie, animalAux.specie);


	animalAux.greutate = menuEntries[indx].contAnimal.greutate;
	menuEntries[indx].contAnimal.greutate = menuEntries[indx2].contAnimal.greutate;
	menuEntries[indx2].contAnimal.greutate = animalAux.greutate;

	animalAux.mancare = menuEntries[indx].contAnimal.mancare;
	menuEntries[indx].contAnimal.mancare = menuEntries[indx2].contAnimal.mancare;
	menuEntries[indx2].contAnimal.mancare = animalAux.mancare;

	animalAux.intakeMancare = menuEntries[indx].contAnimal.intakeMancare;
	menuEntries[indx].contAnimal.intakeMancare = menuEntries[indx2].contAnimal.intakeMancare;
	menuEntries[indx2].contAnimal.intakeMancare = animalAux.intakeMancare;

}

void calcMancare(){
	 dailyIntake = (((menuEntries[selectedIndex].contAnimal.intakeMancare)*menuEntries[selectedIndex].contAnimal.greutate)/100);
	 maximumDays = menuEntries[selectedIndex].contAnimal.mancare/dailyIntake;
	 mancare = menuEntries[selectedIndex].contAnimal.mancare;

}

void saveCalculatedData(){

	calendarAnimale = fopen("calendarAnimale.txt", "w");

	if(!calendarAnimale) Error(5);

	int aux = selectedIndex;

	selectedIndex=0;

	while(selectedIndex < sizeOfEntries){

		calcMancare();
		fprintf(calendarAnimale, "%s va necesita un resupply de mancare dupa: %d zile\n",
				menuEntries[selectedIndex].contAnimal.nume,
				(int)maximumDays);
		selectedIndex++;
	}
	fclose(calendarAnimale);
	selectedIndex = aux;



}

void sortEntries(){

	switch(sortingMode){

	/*sort by name*/

	case 0:

		for(int i = 0; i< sizeOfEntries - 1; i++){
			for(int j = 0; j < sizeOfEntries - i - 1; j++){
				if(strcmp(menuEntries[j].contAnimal.nume, menuEntries[j+1].contAnimal.nume) > 0){ /*>0 str2 vine inainte de str1*/

					swapEntries(j, j+1);
				}
			}
		}
		break;

	/*sort by weight*/
	case 1:
		for(int i = 0; i< sizeOfEntries - 1; i++){
					for(int j = 0; j < sizeOfEntries - i - 1; j++){
						if(menuEntries[j].contAnimal.greutate < menuEntries[j+1].contAnimal.greutate){ /*>0 str2 vine inainte de str1*/

							swapEntries(j, j+1);
						}
					}
				}

		break;

	/*sort by species*/
	case 2:

		for(int i = 0; i< sizeOfEntries - 1; i++){
					for(int j = 0; j < sizeOfEntries - i - 1; j++){
						if(strcmp(menuEntries[j].contAnimal.specie, menuEntries[j+1].contAnimal.specie) > 0){ /*>0 str2 vine inainte de str1*/

							swapEntries(j, j+1);
						}
					}
				}

		break;

	default: printf("sortingFailed"); break;

	}

}


void inputManager(unsigned char key, int mx, int my){

	switch(key){

	case 'w':

		if(selectedIndex-1 >= 0){

			menuEntries[selectedIndex].selected = 0;
			selectedIndex--;
			menuEntries[selectedIndex].selected = 1;
		}
		break;

	case 's':

		if(selectedIndex+1 < sizeOfEntries){
			menuEntries[selectedIndex].selected = 0;
			selectedIndex++;
			menuEntries[selectedIndex].selected = 1;
		}
		break;

	case 't':

		if(sortingMode < 2){
			sortingMode++;
		}
		else sortingMode = 0;


		sortEntries();
		break;

	case 'l':

		menuEntries[selectedIndex].contAnimal.intakeMancare++;

		break;

	case 'j':

		if(menuEntries[selectedIndex].contAnimal.intakeMancare > 1)
		menuEntries[selectedIndex].contAnimal.intakeMancare--;

		break;

	case 'k':

		if(menuEntries[selectedIndex].contAnimal.mancare > 0)
		menuEntries[selectedIndex].contAnimal.mancare--;

		break;

	case 'i':

		menuEntries[selectedIndex].contAnimal.mancare++;

		break;

	case 'v':

		saveCalculatedData();


		break;
	}





	glutPostRedisplay();
}

void initFisiere(){

	registruAnimale = fopen("registruAnimale.txt", "r");

	if(!registruAnimale) Error(1);

	for(int i = 0; i < sizeOfEntries; i++){

		char auxNume[32];
		char auxSpecie[32];

		fscanf(registruAnimale, "%s%s%f%f%f",
				auxNume,
				auxSpecie,
				&menuEntries[i].contAnimal.greutate,
				&menuEntries[i].contAnimal.mancare,
				&menuEntries[i].contAnimal.intakeMancare);

		strcpy(menuEntries[i].contAnimal.nume, auxNume);
		strcpy(menuEntries[i].contAnimal.specie, auxSpecie);


	}



}

void initAnimale(){

	for(int i = 0; i < sizeOfEntries; i++){

		strcpy(menuEntries[i].contAnimal.nume, "[empty]");
		strcpy(menuEntries[i].contAnimal.specie, "[empty]");
		menuEntries[i].contAnimal.greutate = .0f;
		menuEntries[i].contAnimal.intakeMancare = .0f;
		menuEntries[i].contAnimal.mancare = .0f;

	}
}

void initEntries(){

	for(int i = 0; i < sizeOfEntries; i++){
		menuEntries[i].selected = 0;
	}

	menuEntries[selectedIndex].selected = 1;
}



void drawEntries(float defx1, float defy1, float defx2, float defy2){


	for(int i = lowerLimit; i < sizeOfEntries; i++){


		if(i==0){
			menuEntries[i].x1 = defx1;
			menuEntries[i].y1 = defy1;
			menuEntries[i].x2 = defx2;
			menuEntries[i].y2 = defy2;
		}
		else{

			menuEntries[i].x1 = menuEntries[i-1].x1;
			menuEntries[i].y1 = menuEntries[i-1].y1-.11f;
			menuEntries[i].x2 = menuEntries[i-1].x2;
			menuEntries[i].y2 = menuEntries[i-1].y2-.11f;
		}



		if(menuEntries[i].selected == 1){
			rect(menuEntries[i].x1, menuEntries[i].y1, menuEntries[i].x2, menuEntries[i].y2, 0.1f,0.1f,0.1f);
			text(menuEntries[i].contAnimal.nume, menuEntries[i].x1+0.14f, menuEntries[i].y1-0.075, 1.0f,1.0f,1.0f,3);
		}
		else{
			rect(menuEntries[i].x1, menuEntries[i].y1, menuEntries[i].x2, menuEntries[i].y2, 1.0f,1.0f,1.0f);
			text(menuEntries[i].contAnimal.nume, menuEntries[i].x1+.03f, menuEntries[i].y1-0.075, 0.0f,0.0f,0.0f,3);
		}
	}
}

void graph(float x1, float y1, float x2, float y2, float bg_r, float bg_g, float bg_b, float r, float g, float b){

	float xstep = ((x1+.1)-(x2-.1))/(maximumDays+1);
	if(xstep<0) xstep=xstep*-1;

	float ystep = ((y2+.2)-(y1-.6))/menuEntries[selectedIndex].contAnimal.mancare;
	if(ystep<0) ystep=ystep*-1;

	float y = y1-.7f;



	/*background*/
	rect(x1+.05f,y1-.5,x2-.05f,y2+.05,bg_r,bg_g,bg_b);
	text("Zile", x2-.20, y2+.10f, 1.0f,1.0f,1.0f, 2);
	text("Mancare (KG)", x1+.1f, y1-.56, 1.0f,1.0f,1.0f, 2);

	glBegin(GL_LINES);

	/*GRILA*/
	glColor3f(bg_r+.1f,bg_g+.1f,bg_b+.1f);

		for(float y = y2+.2; y < y1-.6; y+=ystep){
			glVertex2f(x1+.2f, y);
			glVertex2f(x2-.1f, y);
		}
		for(float x = x1+.2; x < x2-.1; x+=xstep){
			glVertex2f(x, y2+.2f);
			glVertex2f(x, y1-.6);
		}

	glColor3f(r,g,b);
	/*OX*/
	glVertex2f(x1+.1f, y2+.2f);
	glVertex2f(x2-.1f, y2+.2f);

	/*SEGEATA OX*/
	glVertex2f(x2-.1f, y2+.2f);
	glVertex2f(x2-.15f, y2+.22f);

	glVertex2f(x2-.1f, y2+.2f);
	glVertex2f(x2-.15f, y2+.18f);

	/*OY*/
	glVertex2f(x1+.2f, y1-.6);
	glVertex2f(x1+.2f, y2+.1f);

	/*SEGEATA OY*/
	glVertex2f(x1+.2f, y1-.6f);
	glVertex2f(x1+.215f, y1-.65f);

	glVertex2f(x1+.2f, y1-.6f);
	glVertex2f(x1+.185f, y1-.65f);


	if (menuEntries[selectedIndex].contAnimal.mancare > 0){
		/*graph*/
		for(float x = x1+.2; x < x2-.2; x+=xstep){
			glVertex2f(x, y);
			mancare = mancare - (dailyIntake + rand()%3-1);
			y = (mancare/menuEntries[selectedIndex].contAnimal.mancare)*y1-.7;
			if(y < y2+.2) y = y2+.2;
			if(y > y1-.6) y = y1-.6;
			else glVertex2f(x+xstep, y);
		}

	}
	else {glEnd(); text("ADAUGATI MANCARE!", (x1-.5+x2-.05f)/2, (y1-.5+y2+.05)/2, 1.0f,0.5f,0.5f, 3);}


	glEnd();



}

void drawInfo(float x1, float y1, float x2, float y2){

	calcMancare();

	rect(x1,y1,x2,y2,1.0f,0.9f,0.9f);
	rect(x1+.03f,y1-.02f,x2-.03f,y2+1.35f,0.8,0.6,0.6);

	/*GRAFIC*/
	graph(x1,y1,x2,y2,.0,.0,.0,1.0,1.0,1.0);

	/*NUME*/
	char infoName[64] = "NUME: ";
	strcat(infoName, menuEntries[selectedIndex].contAnimal.nume);
	text(infoName, x1+.05f,y1-.1f, 1.0f, 1.0f, 1.0f, 3);

	/*RASA*/
	char infoRasa[64] = "RASA: ";
	strcat(infoRasa, menuEntries[selectedIndex].contAnimal.specie);
	text(infoRasa, x1+.05f,y1-.2f, 1.0f, 1.0f, 1.0f, 3);

	/*GREUTATEA*/
	char infoGreutate[32];
	sprintf(infoGreutate, "GREUTATE: %g KG", menuEntries[selectedIndex].contAnimal.greutate);
	text(infoGreutate, x1+.6f,y1-.1f, 1.0f, 1.0f, 1.0f, 3);

	/*MANCARE*/
	char infoMancare[32];
	sprintf(infoMancare, "MANCARE: %g KG", menuEntries[selectedIndex].contAnimal.mancare);
	text(infoMancare, x1+.6f,y1-.2f, 1.0f, 1.0f, 1.0f, 3);

	/*INTAKE*/
	char infoIntake[32];
	sprintf(infoIntake, "RAPORT CONSUM: %g %%", menuEntries[selectedIndex].contAnimal.intakeMancare);
	text(infoIntake, x1+.05f,y1-.3f, 1.0f, 1.0f, 1.0f, 3);

	/*DAILY INTAKE KGS*/
	char dailyIntakeInfo[32];
	sprintf(dailyIntakeInfo, "CONSUM ZILNIC: %g KG", dailyIntake);
	text(dailyIntakeInfo, x1+.05f,y1-.4f, 1.0f, 1.0f, 1.0f, 3);

	/*ZILE REMANENTE*/
	char infoDays[32];
	sprintf(infoDays, "ZILE REMANENTE: %d", (int)maximumDays);
	if(maximumDays > 10) text(infoDays, x1+.8f,y1-.3f, 0.8f, 1.0f, 0.8f, 3);
	else if (maximumDays < 5) text(infoDays, x1+.8f,y1-.3f, 1.0f, 0.45, 0.45, 3);
	else text(infoDays, x1+.8f,y1-.3f, 1.0f, 1.0f, 1.0f, 3);



}



void display(){

	glClearColor(0.7f,.5f,0.5f,.5f);
	glClear(GL_COLOR_BUFFER_BIT);


	/*TITLE BAR*/
	rect(-1.0f, 1.0f, 1.0f, 0.8f, 0.1f, .1f, .1f);
	text("Gradina Zoologica Virtuala", -0.4f, 0.88f, 1.0f,1.0f,1.0f, 3);
	text("PORTA STEFANO", -0.96f, 0.93f, 1.0f,1.0f,1.0f, 1);
	char strSortingMode[32];
	sprintf(strSortingMode, "SortingMode: %d", sortingMode);
	text(strSortingMode, 0.60f, 0.93f, 1.0f,1.0f,1.0f, 2);

	/*SIDE BAR*/
	rect(-1.0f, 0.8f, -0.5f, -1.0f, 1.0f,0.5f,0.5f);

	/*ENTRIES*/
	drawEntries(-0.99f, 0.79f, -0.51f, 0.69f);
	drawInfo(-0.5,0.8f,1.0f,-1.0f);






	glFlush();
}

int main(int argc, char** argv){
	srand(time(0));
	selectedIndex = 0;
	initAnimale();
	initFisiere();
	initEntries();
	sortEntries();

	glutInit(&argc,argv);
	glutInitWindowSize(600,500);
	glutInitWindowPosition(50,50);
	glutCreateWindow("GRADINA ZOOLOGICA VIRTUALA - PORTA STEFANO 6104");
	glutKeyboardFunc(inputManager);
	glutDisplayFunc(display);
    /*glutIdleFunc(display);*/
	glutMainLoop();



	return 0;

}




