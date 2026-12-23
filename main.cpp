#include "raylib.h"
#define CANTIDAD_ESTRELLAS 100
#define CANTIDAD_NUBES 4

void dibujarIluminacion(Vector2 centro, float radio, Color color1, Color color2);
void posicionesX(int* arrX, int c, int const screenWidth);
void posicionesY(int* arrY, int c, int const screenHeight);
void radios(int* arr, int c);
void ColorEstrellas(Color* arr, int c);
void dibujarCrateres();
void dibujarNube(int x, int y, float escala, Color color);

int main(){
	int const screenWidth = 1280;
	int const screenHeight = 720;

	Color colorSuperior = {30, 60, 100, 255};
	Color colorInferior = {70, 60, 120, 255};
	
	// Iluminacion 1
	Color colorIluminacion1 = {100, 180, 210, 150};
	Color ColorExteriorTransparente = {0, 0, 0, 0};
	Vector2 circulo1 = {300, 360};
	
	// Iluminacion 2	
	Vector2 circulo2 = {950, 300};
	Color colorIluminacion2 = {130, 100, 190, 150};
	
	// Iluminacion 3
	Vector2 circulo3 = {640, 500};
	Color colorIluminacion3 = {100, 60, 170, 100};

	// Arreglos para estrellas
	int posX[CANTIDAD_ESTRELLAS]; posicionesX(posX, CANTIDAD_ESTRELLAS, screenWidth); 
	int posY[CANTIDAD_ESTRELLAS]; posicionesY(posY, CANTIDAD_ESTRELLAS, screenHeight);
	int r[CANTIDAD_ESTRELLAS]; radios(r, CANTIDAD_ESTRELLAS);
	Color estrellasColor[CANTIDAD_ESTRELLAS]; ColorEstrellas(estrellasColor, CANTIDAD_ESTRELLAS);

	// Color para la luna
	Color colorLuna = {220, 235, 255, 255};
	Color iluminacionLuna = {100, 180, 255, 15};

	// Arreglos para nubes
	int nubesX[CANTIDAD_NUBES] = {200, 480, 760, 990};
	int nubesY[CANTIDAD_NUBES] = {540, 480, 390, 235};
	float escalaNubes[CANTIDAD_NUBES] = {1.1f, 1.3f, 0.9f, 0.75f};
	Color colorNube = {55, 60, 110, 255};
	Color colorNubeDelantera = {65, 70, 125, 255};

	InitWindow(screenWidth, screenHeight, "Cielo Dibujado");
	SetTargetFPS(60);
	
	while(!WindowShouldClose()){
		BeginDrawing();
			DrawRectangleGradientV(
				0, 0,
				screenWidth, screenHeight,
				colorSuperior,
				colorInferior
			);

			dibujarIluminacion(circulo1, 400, colorIluminacion1, ColorExteriorTransparente);
			dibujarIluminacion(circulo2, 400, colorIluminacion2, ColorExteriorTransparente);
			dibujarIluminacion(circulo3, 500, colorIluminacion3, ColorExteriorTransparente);

			// Dibujar estrellas
			for(int i = 0; i < CANTIDAD_ESTRELLAS; i++){
				DrawCircle(posX[i], posY[i], r[i], estrellasColor[i]);
			}

			// Dibujar nubes del fondo 
			for(int i = 0; i < CANTIDAD_NUBES - 1; i++){
				dibujarNube(nubesX[i], nubesY[i], escalaNubes[i], colorNube);
			}

			// Dibujar luna
			DrawCircle(1050, 150, 140, iluminacionLuna);
			DrawCircle(1050, 150, 120, Fade(iluminacionLuna, 0.1f));
			DrawCircle(1050, 150, 100, colorLuna);

			// Dibujar crateres
			dibujarCrateres();

			// Dibujar nube delantera
			dibujarNube(nubesX[3], nubesY[3], escalaNubes[3], colorNubeDelantera);

		EndDrawing();
	}

	CloseWindow();	

	return 0;
}

void dibujarIluminacion(Vector2 centro, float radio, Color color1, Color color2){
	DrawCircleGradient(centro, radio, color1, color2);
}

void posicionesX(int* arrX, int c, int const screenWidth){
	int x;
	for(int i = 0; i < c; i++){
		x = GetRandomValue(0, screenWidth);
		arrX[i] = x;
	}
}

void posicionesY(int* arrY, int c, int const screenHeight){
	int y;
	for(int i = 0; i < c; i++){
		y = GetRandomValue(0, screenHeight);
		arrY[i] = y;
	}
}

void radios(int* arr, int c){
	int r;
	for(int i = 0; i < c; i++){
		r = GetRandomValue(1, 5);
		arr[i] = r;
	}
}

void ColorEstrellas(Color* arr, int c){
	int A; int n;
	for(int i = 0; i < c; i++){
		A = GetRandomValue(100, 255);
		n = GetRandomValue(1, 3);
		switch (n){
			case 1:
				arr[i].r = 255; arr[i].g = 255; arr[i].b = 255; arr[i].a = A;
				break;
			case 2:
				arr[i].r = 135; arr[i].g = 206; arr[i].b = 250; arr[i].a = A;
				break;
			case 3:
				arr[i].r = 180; arr[i].g = 130; arr[i].b = 255; arr[i].a = A;
				break;
		}
	}
}

void dibujarCrateres(){
	Color c = {195, 210, 235, 255};
	DrawCircle(1015, 130, 18, c);
	DrawCircle(1095, 145, 14, c);
	DrawCircle(1070, 200, 12, c);
	DrawCircle(1025, 185, 8, c);
}

void dibujarNube(int x, int y, float escala, Color color){
	Rectangle base = {(float)x, (float)y, 160 * escala, 40 * escala};
	DrawRectangleRounded(base, 1.0f, 10, color);
	DrawCircle(x + 55 * escala, y + 5 * escala, 35 * escala, color);
	DrawCircle(x + 105 * escala, y + 12 * escala, 25 * escala, color);
}

