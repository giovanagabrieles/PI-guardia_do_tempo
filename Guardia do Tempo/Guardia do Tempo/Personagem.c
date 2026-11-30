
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
    ALLEGRO_BITMAP* spriteJump,
    int quadroJump,
    bool personagemAndando,
    bool personagemPulando,
    bool olhandoEsquerda
) {
    if (!personagemVisivel) {
        return;
    }

    // TAMANHO VISUAL DO SPRITE
    float larguraSprite = 60;
    float alturaSprite = 85;

    // IDLE UM POUCO MENOR QUE WALK E JUMP
    if (!personagemAndando && !personagemPulando && quadroJump != 2) {
        larguraSprite = 56;
        alturaSprite = 80;
    }
    else {
        larguraSprite = 60;
        alturaSprite = 85;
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

    // ANIMACAO JUMP
    if ((personagemPulando || quadroJump == 2) && spriteJump != NULL) {

        if (quadroJump < 0 || quadroJump > 2) {
            quadroJump = 0;
        }

        // RECORTES DAS AREAS VISIVEIS DE CADA QUADRO
        int origemX[3] = { 36, 388, 742 };
        int origemY[3] = { 24, 47, 60 };

        int larguraQuadro[3] = { 255, 257, 216 };
        int alturaQuadro[3] = { 320, 298, 286 };

        // MANTEM A ALTURA VISUAL PROXIMA A ANIMACAO WALK
        float alturaJump = 73.4f;
        float larguraJump =
            (float)larguraQuadro[quadroJump] *
            alturaJump / alturaQuadro[quadroJump];

        float destinoJumpX =
            posicaoX + larguraPersonagem / 2
            - larguraJump / 2 - cameraX;

        float destinoJumpY =
            posicaoY + alturaPersonagem - alturaJump;

        al_draw_scaled_bitmap(
            spriteJump,
            origemX[quadroJump],
            origemY[quadroJump],
            larguraQuadro[quadroJump],
            alturaQuadro[quadroJump],
            destinoJumpX,
            destinoJumpY,
            larguraJump,
            alturaJump,
            espelhamento
        );
    }

    // ANIMACAO WALK
    else if (personagemAndando && spriteWalk != NULL) {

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