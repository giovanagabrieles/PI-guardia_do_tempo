#include "Objetos.h"
#include <allegro5/allegro_primitives.h>
#include <math.h>


// Desenha o objeto interativo no cenario
void desenhar_objeto_interativo(objetoInterativo objeto,
    float cameraX, bool pertoDoObjeto, bool objetoEncontrado,
    ALLEGRO_FONT* fonte, int faseAtual, ALLEGRO_BITMAP* imagemObjeto)
{
    ALLEGRO_COLOR corObjeto;


    // Desenha a imagem do objeto histórico
    if (imagemObjeto != NULL) {

        float larguraOriginal = al_get_bitmap_width(imagemObjeto);
        float alturaOriginal = al_get_bitmap_height(imagemObjeto);

        // Mantém a proporção e limita o tamanho visual a 70x70
        float escala = 60.0f / fmaxf(larguraOriginal, alturaOriginal);

        float larguraImagem = larguraOriginal * escala;
        float alturaImagem = alturaOriginal * escala;

        // Centraliza a imagem sobre a área de colisão
        float desenhoX = objeto.x - cameraX +
            (objeto.largura - larguraImagem) / 2.0f;

        float desenhoY = objeto.y + objeto.altura - alturaImagem;




        // Brilho dourado discreto antes da coleta
        if (!objetoEncontrado) {

            ALLEGRO_COLOR brilho = al_map_rgba(255, 215, 140, 10);

            // Uma única camada ao redor da silhueta
            for (int i = -1; i <= 1; i++) {
                for (int j = -1; j <= 1; j++) {

                    if (i == 0 && j == 0)
                        continue;

                    al_draw_tinted_scaled_bitmap(
                        imagemObjeto,
                        brilho,
                        0, 0,
                        larguraOriginal, alturaOriginal,
                        desenhoX + i * 2.5f,
                        desenhoY + j * 2.5f,
                        larguraImagem,
                        alturaImagem,
                        0
                    );
                }
            }
        }



        // Desenha a imagem principal
        ALLEGRO_COLOR corImagem;

        if (objetoEncontrado) {
            // Objeto coletado: fica parcialmente transparente
            corImagem = al_map_rgba(255, 255, 255, 140);
        }
        else {
            // Objeto ainda não coletado: aparência normal
            corImagem = al_map_rgba(255, 255, 255, 255);
        }

        al_draw_tinted_scaled_bitmap(
            imagemObjeto,
            corImagem,
            0, 0,
            larguraOriginal, alturaOriginal,
            desenhoX,
            desenhoY,
            larguraImagem,
            alturaImagem,
            0
        );
    }



    if (pertoDoObjeto && !objetoEncontrado) {
        al_draw_text(
            fonte,
            al_map_rgb(255, 255, 255),
            objeto.x - cameraX,
            objeto.y - 25, 0,
            "Pressione E para interagir");
    }
}

// Desenha a caixa de informacao historica
void desenhar_caixa_informacao(objetoInterativo objeto,
    ALLEGRO_FONT* fonte, bool mostrarInformacao, int faseAtual)
{
    if (mostrarInformacao) {

        ALLEGRO_COLOR corDestaque;

        if (faseAtual == 1) {
            // Egito: dourado
            corDestaque = al_map_rgb(255, 200, 0);
        }
        else {
            // Grecia: bronze
            corDestaque = al_map_rgb(205, 127, 50);
        }

        al_draw_filled_rounded_rectangle(340, 200, 940, 520, 20, 20,
            al_map_rgba(0, 0, 0, 230));

        al_draw_rounded_rectangle(340, 200, 940, 520, 20, 20,
            corDestaque, 3);

        al_draw_text(fonte, corDestaque, 640, 240,
            ALLEGRO_ALIGN_CENTER, objeto.titulo);

        al_draw_multiline_text(fonte, al_map_rgb(255, 255, 255),
            390, 300, 500, 30, 0, objeto.descricao);

        al_draw_text(fonte, al_map_rgb(200, 200, 200), 640, 470,
            ALLEGRO_ALIGN_CENTER, "Aperte E para fechar");
    }
}