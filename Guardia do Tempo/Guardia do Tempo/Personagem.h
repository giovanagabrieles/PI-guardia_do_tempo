#ifndef PERSONAGEM_H
#define PERSONAGEM_H

#include <stdbool.h>
#include <allegro5/allegro.h>

// FUNCAO DE DESENHO DO PERSONAGEM
void desenhar_personagem(
    float posicaoX,
    float posicaoY,
    float larguraPersonagem,
    float alturaPersonagem,
    float cameraX,
    bool personagemVisivel,
    ALLEGRO_BITMAP* spriteIdle,
    int quadroIdle,
    ALLEGRO_BITMAP* spriteWalk,
    int quadroWalk,
    ALLEGRO_BITMAP* spriteJump,
    int quadroJump,
    bool personagemAndando,
    bool personagemPulando,
    bool olhandoEsquerda
);

#endif