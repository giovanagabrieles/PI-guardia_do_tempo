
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
    int quadroIdle
) {
    if (!personagemVisivel) {
        return;
    }

    if (spriteIdle != NULL) {

        // REGIOES DOS DOIS QUADROS DO IDLE
        int origemX = (quadroIdle == 0) ? 95 : 370;
        int origemY = 245;
        int larguraQuadro = 225;
        int alturaQuadro = 330;

        // TAMANHO VISUAL DO SPRITE
        float larguraSprite = 60;
        float alturaSprite = 85;

        // CENTRALIZA O SPRITE NA CAIXA DE COLISAO
        float destinoX =
            posicaoX + larguraPersonagem / 2
            - larguraSprite / 2 - cameraX;

        // ALINHA OS PES COM A BASE DA CAIXA DE COLISAO
        float destinoY =
            posicaoY + alturaPersonagem - alturaSprite;

        al_draw_scaled_bitmap(
            spriteIdle,
            origemX, origemY,
            larguraQuadro, alturaQuadro,
            destinoX, destinoY,
            larguraSprite, alturaSprite,
            0
        );
    }
}
