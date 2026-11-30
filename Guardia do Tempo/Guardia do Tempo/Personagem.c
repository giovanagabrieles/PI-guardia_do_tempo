
#include "Personagem.h"

// DESENHA O PERSONAGEM

#include "Personagem.h"

// DESENHA O PERSONAGEM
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
    bool personagemAndando,
    bool olhandoEsquerda
) {
    if (!personagemVisivel) {
        return;
    }

    // TAMANHO VISUAL DO SPRITE
    float larguraSprite = 60;
    float alturaSprite = 85;

    // IDLE UM POUCO MENOR QUE WALK
    if (!personagemAndando) {
        larguraSprite = 56;
        alturaSprite = 80;
    }

    // POSICIONAMENTO DO SPRITE
    float destinoX =
        posicaoX + larguraPersonagem / 2
        - larguraSprite / 2 - cameraX;

    float destinoY =
        posicaoY + alturaPersonagem - alturaSprite;

    if (personagemAndando) {
        destinoY += 5;
    }

    // INVERTE O SPRITE QUANDO OLHA PARA A ESQUERDA
    int espelhamento = olhandoEsquerda
        ? ALLEGRO_FLIP_HORIZONTAL
        : 0;

    // ANIMACAO DE CAMINHADA
    if (personagemAndando && spriteWalk != NULL) {

        // LIMITA O QUADRO ENTRE 0 E 3
        if (quadroWalk < 0 || quadroWalk > 3) {
            quadroWalk = 0;
        }

        al_draw_scaled_bitmap(
            spriteWalk,
            quadroWalk * 256, 0,
            256, 336,
            destinoX, destinoY,
            larguraSprite, alturaSprite,
            espelhamento
        );
    }

    // ANIMACAO IDLE
    else if (spriteIdle != NULL) {

        int origemX = (quadroIdle == 0) ? 95 : 370;
        int origemY = 245;

        al_draw_scaled_bitmap(
            spriteIdle,
            origemX, origemY,
            225, 330,
            destinoX, destinoY,
            larguraSprite, alturaSprite,
            espelhamento
        );
    }
}
