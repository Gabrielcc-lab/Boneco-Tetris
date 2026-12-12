#include <stdio.h>
#include "raylib.h"
#include <math.h>

enum pos {
        no_chao,
        subindo,
        caindo
    };

struct sobrevivente{
        float x;
        float y;
        float largura;
        float altura;
        float velocidade;
        float velocidadey;
        enum pos estado;
    };

float Horizontal(float a, float b, float c){
    if (IsKeyDown(KEY_D)){
        a += b * c;
    }
    if (IsKeyDown(KEY_A)){
        a -= b * c;
    }

    if (a < 40){
        a = 40;
    }
    if (a > 224){
        a = 224;
    }
    return a;
}

float queda(float a, float b, float c){
   a += b * c;
   if(a >390){
    a = 390;
   }
   return a;

}

float subida(float a, float b, float c){
   a -= b * c;
   if(a  < 450){
    a = 450;
   }
   return a;

}

struct sobrevivente Vertical(struct sobrevivente jogador, float dt){
   
    if(jogador.estado == no_chao && IsKeyPressed(KEY_W)){
    jogador.estado = subindo;
    }
   
    if (jogador.estado == subindo){
        jogador.y = subida(jogador.y, dt, jogador.velocidadey);
    }

    if(jogador.estado == subindo && jogador.y == 450){jogador.estado = caindo;}

    else if(jogador.estado == caindo){
        jogador.y = queda(jogador.y, dt, jogador.velocidadey);

        if(jogador.y == 550){
            jogador.estado = no_chao;
        }
    }
   return jogador;
}

int main(){

  InitWindow(600, 420, "Tetris");
  SetTargetFPS(60);

  int matriz[22][10] = {0};

  for(int i = 0; i <= 9; i ++){
    matriz[21][i] = 1;
  }

  for(int i = 18; i <= 20; i++){
    for(int j = 3; j <= 5; j++){
        matriz[i][j] = 1;
    }
  }

struct sobrevivente jogador = {.x = 132, .y = 320, .largura = 16, .altura = 30, .velocidade = 300, .velocidadey = 200, .estado = caindo,};

// Responsável pela janela
   while(!WindowShouldClose()){
    
    float dt = GetFrameTime();
    jogador.x = Horizontal(jogador.x, dt, jogador.velocidade);
    float pos_anterior = jogador.y - jogador.largura;
    jogador = Vertical(jogador, dt);
    
    Rectangle hitbox = {
        jogador.x,
        jogador.y,
        jogador.largura,
        jogador.altura,
    };
    Color boneco = RED;

    float linha_inicial = jogador.y/20;
    float linha_final = ceilf((jogador.y+jogador.altura)/20) - 1;
    float coluna_inicial = (jogador.x - 40)/20;
    float coluna_final = ceilf((jogador.x+jogador.largura-40)/20) - 1;

    for(int i = linha_inicial; i <= linha_final; i++){
        if(i >= 0 && i <= 21){
        for(int j = coluna_inicial; j <= coluna_final; j++){
            if (j >= 0 && j <= 9){
                matriz;
            }


        }
    }}

   /* if(CheckCollisionRecs(hitbox, plataforma)){
        boneco = RED;
        if(jogador.estado == caindo){
            jogador.estado = no_chao;
            jogador.y = plataforma.y - jogador.altura;}}
    if((jogador.x + jogador.largura <= plataforma.x || jogador.x >= plataforma.x + plataforma.width)
        && jogador.estado == no_chao && jogador.y < 550){
        jogador.estado = caindo;
    } */

    BeginDrawing();
    ClearBackground(BLACK);
        DrawRectangle(jogador.x,jogador.y,
                    jogador.largura,jogador.altura,
                    boneco);
        for(int i = 0; i <= 20; i++){
            for(int j = 0; j <= 9; j++){
                if(matriz[i][j] == 1){
                    DrawRectangle(j*20+40, i*20, 20,20,BLUE);
                }
            }
        }

        
    EndDrawing();
   }
   CloseWindow();



}