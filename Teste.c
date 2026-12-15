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
    float limite_pulo;
    };

struct indices
{
    int linha_inicial;
    int linha_final;
    int coluna_inicial;
    int coluna_final;
    int linha_de_apoio;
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

float subida(float a, float b, float c, float d){
   a -= b * c;
   if(a  < d){
    a = d;
   }
   return a;

}




struct sobrevivente Vertical(struct sobrevivente jogador, float dt){
   
    if(jogador.estado == no_chao && IsKeyPressed(KEY_W)){
    jogador.limite_pulo = jogador.y - 100;
    jogador.estado = subindo;
    }
   
    if (jogador.estado == subindo){
        jogador.y = subida(jogador.y, dt, jogador.velocidadey,jogador.limite_pulo);
    }

    if(jogador.estado == subindo && jogador.y == jogador.limite_pulo){jogador.estado = caindo;}

    else if(jogador.estado == caindo){
        jogador.y = queda(jogador.y, dt, jogador.velocidadey);

        if(jogador.y == 390){
            jogador.estado = no_chao;
        }
    }
   return jogador;
}

struct indices calcularindices(struct sobrevivente jogador){
    struct indices ind;
    ind.linha_inicial = jogador.y/20;
    ind.linha_final = ceilf((jogador.y+jogador.altura)/20) - 1;
    ind.coluna_inicial = (jogador.x - 40)/20;
    ind.coluna_final = ceilf((jogador.x+jogador.largura-40)/20) - 1;
    ind.linha_de_apoio = ind.linha_final+1;
    return ind;
}

struct sobrevivente ColisaoHorizontal(struct sobrevivente jogador, float x_anterior, int matriz[22][10]){
   
    struct indices ind = calcularindices(jogador);

   for(int i = ind.linha_inicial; i <= ind.linha_final; i++){
        if(i >= 0 && i <= 21){
            for(int j = ind.coluna_inicial; j <= ind.coluna_final; j++){
                if( j >= 0 && j <= 9){
                    if(matriz[i][j] == 1){
                        if(jogador.x > x_anterior && x_anterior + jogador.largura <= j*20+40){
                            jogador.x = j*20+40 - jogador.largura;
                        }
                        if(jogador.x < x_anterior && x_anterior >= j*20+40+20){
                            jogador.x = j*20+40+20 ;
                        }
                    }
                }
            }
        }
    }
    return jogador;
}

struct sobrevivente ColisaoVertical(struct sobrevivente jogador,float pos_anterior, int matriz[22][10]){
    
    struct indices ind = calcularindices(jogador);

    
    for(int i = ind.linha_inicial; i <= ind.linha_final; i++){
        if(i >= 0 && i <= 21){
        for(int j = ind.coluna_inicial; j <= ind.coluna_final; j++){
            if (j >= 0 && j <= 9){
                if(matriz[i][j] == 1){
                    if(pos_anterior <= i*20){
                        if(jogador.estado == caindo){
                            jogador.y = i*20-30;
                            jogador.estado = no_chao;
                        }
                    }
                    if(pos_anterior - jogador.altura >= i*20+20 && jogador.estado == subindo){
                        jogador.y = i*20+20;
                        jogador.estado = caindo;
                    }
                }
                
            }


        }
    }}
    return jogador;
}

struct sobrevivente VerificarApoio(struct sobrevivente jogador, int matriz [22][10]){
    
    struct indices ind = calcularindices(jogador);
    
    bool apoiado = false;
    if(jogador.estado == no_chao ){
        for(int i = ind.coluna_inicial; i<= ind.coluna_final; i++){
             if(ind.linha_de_apoio >= 0 && ind.linha_de_apoio <= 21 &&
                   i >= 0 && i <= 9 ){
            if(matriz[ind.linha_de_apoio][i] == 1){
                apoiado = true;
            }
        }}
        if (apoiado == false){
            jogador.estado = caindo;
        }}
    return jogador;
}

void DesenharPersonagem(struct sobrevivente jogador){
    DrawRectangle(jogador.x,jogador.y,
                 jogador.largura,jogador.altura, WHITE);
}

void DesenharMatriz(int matriz[22][10]){
    for(int i = 0; i <= 20; i++){
        for(int j = 0; j <= 9; j++){
                if(matriz[i][j] == 1){
                    DrawRectangle(j*20+40, i*20, 20,20,BLUE);
                }
            }
        }
    }

int main(){

InitWindow(600, 420, "Tetris");
SetTargetFPS(60);

int matriz[22][10] = {0};

for(int i = 0; i <= 9; i ++){
    matriz[21][i] = 1;
  }

for(int i = 16; i <= 18; i++){
    for(int j = 3; j <= 5; j++){
        matriz[i][j] = 1;
    }
  }

struct sobrevivente jogador = {.x = 132, .y = 320, .largura = 16, .altura = 30, 
                                .velocidade = 300, .velocidadey = 200, .estado = caindo, 
                                .limite_pulo = 0,};

// Responsável pela janela
while(!WindowShouldClose()){
    
    float dt = GetFrameTime();
    float x_anterior = jogador.x;
    jogador.x = Horizontal(jogador.x, dt, jogador.velocidade);
    jogador = ColisaoHorizontal(jogador, x_anterior, matriz);
    
    float pos_anterior = jogador.y + jogador.altura;
    jogador = Vertical(jogador, dt);

    jogador = ColisaoVertical(jogador, pos_anterior, matriz);

    jogador = VerificarApoio(jogador, matriz);

    BeginDrawing();
    ClearBackground(BLACK);
       DesenharPersonagem(jogador);
       DesenharMatriz(matriz);
    EndDrawing();
   }
   CloseWindow();



}