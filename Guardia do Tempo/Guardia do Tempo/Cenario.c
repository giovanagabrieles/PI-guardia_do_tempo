#include "Cenario.h"
#include <allegro5/allegro_primitives.h>

// Desenha todas as plataformas do cenario

void desenhar_plataformas(
    plataforma plataformas[],
    int qtdPlataformas,
    float cameraX,
    int faseAtual
) {
    for (int i = 0; i < qtdPlataformas; i++) {

        float x = plataformas[i].x - cameraX;
        float y = plataformas[i].y;
        float largura = plataformas[i].largura;
        float altura = plataformas[i].altura;

        if (faseAtual == 1) {

            // Corpo principal de arenito
            al_draw_filled_rectangle(x, y, x + largura, y + altura, al_map_rgb(181, 138, 85)
            );

            // Superficie superior mais clara
            al_draw_filled_rectangle(x, y, x + largura, y + 5, al_map_rgb(213, 183, 127)
            );

            // Sombra na parte inferior
            al_draw_filled_rectangle(x, y + altura - 4, x + largura, y + altura, al_map_rgb(120, 82, 52)
            );

            // Detalhes discretos na pedra

            // Textura de arenito envelhecido
            ALLEGRO_COLOR manchaEscura = al_map_rgb(139, 91, 52);
            ALLEGRO_COLOR manchaMedia = al_map_rgb(158, 108, 64);
            ALLEGRO_COLOR manchaClara = al_map_rgb(207, 165, 108);
            ALLEGRO_COLOR rachadura = al_map_rgb(119, 82, 54);
            ALLEGRO_COLOR desgaste = al_map_rgb(224, 190, 137);

            // Varia o padrao conforme a plataforma
            int padrao = i % 3;

            // Area disponivel para a textura
            float topoTextura = y + 6;
            float baseTextura = y + altura - 4;

            // Manchas maiores e irregulares
            if (padrao == 0) {

                al_draw_filled_rectangle(x + largura * 0.12f, topoTextura, x + largura * 0.25f, baseTextura, manchaMedia);

                al_draw_filled_rectangle(x + largura * 0.16f, topoTextura + 1, x + largura * 0.22f, baseTextura, manchaEscura);

                al_draw_filled_rectangle(x + largura * 0.57f, topoTextura + 1, x + largura * 0.72f, baseTextura - 1, manchaClara);

            }

            else if (padrao == 1) {

                al_draw_filled_rectangle(x + largura * 0.30f, topoTextura, x + largura * 0.46f, baseTextura, manchaEscura);

                al_draw_filled_rectangle(x + largura * 0.34f, topoTextura + 1, x + largura * 0.43f, baseTextura, manchaMedia);

                al_draw_filled_rectangle(x + largura * 0.75f, topoTextura + 1, x + largura * 0.87f, baseTextura - 1, manchaClara);

            }
            else {

                al_draw_filled_rectangle(x + largura * 0.08f, topoTextura + 1, x + largura * 0.20f, baseTextura - 1, manchaClara);

                al_draw_filled_rectangle(x + largura * 0.48f, topoTextura, x + largura * 0.64f, baseTextura, manchaEscura);

                al_draw_filled_rectangle(x + largura * 0.52f, topoTextura + 1, x + largura * 0.61f, baseTextura, manchaMedia);
            }

            // Rachaduras com pequenas ramificacoes
            float rachaduraX = x + largura * (0.38f + padrao * 0.18f);
            float meioTextura = (topoTextura + baseTextura) / 2.0f;

            al_draw_line( rachaduraX, topoTextura, rachaduraX - 3, meioTextura, rachadura, 1.5);

            al_draw_line(rachaduraX - 3, meioTextura, rachaduraX + 2, baseTextura, rachadura, 1.5);

            al_draw_line(rachaduraX - 3, meioTextura, rachaduraX - 7, meioTextura + 1, rachadura, 1);

            // Pequenas marcas de erosao
            al_draw_line(x + largura * 0.82f, topoTextura + 1, x + largura * 0.90f, topoTextura + 2, desgaste, 1.5
            );

            al_draw_line(x + largura * 0.08f, baseTextura - 1, x + largura * 0.16f, baseTextura, desgaste, 1
            );

        }
        else {

            // GRECIA: MARMORE ANTIGO COM DETALHES GREGOS

            ALLEGRO_COLOR marmore = al_map_rgb(204, 198, 181);
            ALLEGRO_COLOR topo = al_map_rgb(232, 225, 207);
            ALLEGRO_COLOR sombra = al_map_rgb(137, 133, 121);

            ALLEGRO_COLOR veioEscuro = al_map_rgb(157, 153, 141);
            ALLEGRO_COLOR veioClaro = al_map_rgb(220, 214, 198);
            ALLEGRO_COLOR mancha = al_map_rgb(185, 180, 164);

            ALLEGRO_COLOR azulFriso = al_map_rgb(91, 111, 119);
            ALLEGRO_COLOR dourado = al_map_rgb(174, 151, 108);

            int padrao = i % 3;

            // Corpo principal
            al_draw_filled_rectangle(
                x, y,
                x + largura, y + altura,
                marmore
            );

            // Superficie superior
            al_draw_filled_rectangle(
                x, y,
                x + largura, y + 5,
                topo
            );

            // Base sombreada
            al_draw_filled_rectangle(
                x, y + altura - 4,
                x + largura, y + altura,
                sombra
            );


            // TEXTURA INTENSA DE MARMORE

            ALLEGRO_COLOR manchaEscura = al_map_rgb(171, 165, 148);
            ALLEGRO_COLOR manchaClara = al_map_rgb(220, 214, 198);
            ALLEGRO_COLOR veioPrincipal = al_map_rgb(145, 143, 132);
            ALLEGRO_COLOR veioSecundario = al_map_rgb(177, 173, 158);
            ALLEGRO_COLOR reflexoVeio = al_map_rgb(231, 225, 207);

            // Manchas irregulares em diferentes regioes
            if (padrao == 0) {

                al_draw_filled_ellipse(
                    x + largura * 0.20f,
                    y + altura * 0.52f,
                    largura * 0.12f,
                    altura * 0.30f,
                    manchaEscura
                );

                al_draw_filled_ellipse(
                    x + largura * 0.72f,
                    y + altura * 0.48f,
                    largura * 0.10f,
                    altura * 0.25f,
                    manchaClara
                );
            }
            else if (padrao == 1) {

                al_draw_filled_ellipse(
                    x + largura * 0.42f,
                    y + altura * 0.50f,
                    largura * 0.15f,
                    altura * 0.28f,
                    manchaClara
                );

                al_draw_filled_ellipse(
                    x + largura * 0.82f,
                    y + altura * 0.50f,
                    largura * 0.09f,
                    altura * 0.25f,
                    manchaEscura
                );
            }
            else {

                al_draw_filled_ellipse(
                    x + largura * 0.14f,
                    y + altura * 0.50f,
                    largura * 0.10f,
                    altura * 0.27f,
                    manchaClara
                );

                al_draw_filled_ellipse(
                    x + largura * 0.60f,
                    y + altura * 0.50f,
                    largura * 0.14f,
                    altura * 0.30f,
                    manchaEscura
                );
            }

            // Veios principais ramificados
            float veioX = x + largura * (0.25f + padrao * 0.20f);

            al_draw_line(
                veioX, y + 6,
                veioX + 5, y + altura * 0.35f,
                veioPrincipal, 1.8
            );

            al_draw_line(
                veioX + 5, y + altura * 0.35f,
                veioX - 3, y + altura * 0.65f,
                veioPrincipal, 1.8
            );

            al_draw_line(
                veioX - 3, y + altura * 0.65f,
                veioX + 3, y + altura - 5,
                veioPrincipal, 1.8
            );

            // Ramificacoes
            al_draw_line(
                veioX + 5, y + altura * 0.35f,
                veioX + 15, y + altura * 0.48f,
                veioSecundario, 1.3
            );

            al_draw_line(
                veioX - 3, y + altura * 0.65f,
                veioX - 13, y + altura * 0.78f,
                veioSecundario, 1.3
            );

            // Veios secundarios em outra regiao
            al_draw_line(
                x + largura * 0.72f, y + 7,
                x + largura * 0.68f, y + altura * 0.40f,
                veioSecundario, 1.3
            );

            al_draw_line(
                x + largura * 0.68f, y + altura * 0.40f,
                x + largura * 0.76f, y + altura - 5,
                veioSecundario, 1.3
            );

            // Reflexos claros acompanhando os veios
            al_draw_line(
                veioX + 3, y + 7,
                veioX + 8, y + altura * 0.35f,
                reflexoVeio, 1
            );

            al_draw_line(
                veioX + 8, y + altura * 0.35f,
                veioX, y + altura * 0.65f,
                reflexoVeio, 1
            );

            // FRISO GREGO DISCRETO

            float inicioY = y + 10;
            float passo = 20;

            for (float inicioX = x + 8;
                inicioX + passo < x + largura - 5;
                inicioX += passo) {

                al_draw_line(
                    inicioX, inicioY + 7,
                    inicioX, inicioY + 2,
                    azulFriso, 1
                );

                al_draw_line(
                    inicioX, inicioY + 2,
                    inicioX + 6, inicioY + 2,
                    azulFriso, 1
                );

                al_draw_line(
                    inicioX + 6, inicioY + 2,
                    inicioX + 6, inicioY + 6,
                    azulFriso, 1
                );

                al_draw_line(
                    inicioX + 6, inicioY + 6,
                    inicioX + 13, inicioY + 6,
                    azulFriso, 1
                );

                al_draw_line(
                    inicioX + 13, inicioY + 6,
                    inicioX + 13, inicioY + 2,
                    azulFriso, 1
                );

                al_draw_line(
                    inicioX + 13, inicioY + 2,
                    inicioX + 20, inicioY + 2,
                    azulFriso, 1
                );
            }

            // Filete dourado muito sutil
            al_draw_line(
                x + 4, y + 7,
                x + largura - 4, y + 7,
                dourado, 1
            );
        }
            
    }
}


// Desenha todos os obstaculos do cenario

void desenhar_obstaculos(
    obstaculo obstaculos[],
    int qtdObstaculos,
    float cameraX,
    int faseAtual
) {
    for (int i = 0; i < qtdObstaculos; i++) {

        float x = obstaculos[i].x - cameraX;
        float y = obstaculos[i].y;
        float largura = obstaculos[i].largura;
        float altura = obstaculos[i].altura;

        if (faseAtual == 1) {
        

            // Cores do cacto
            ALLEGRO_COLOR verdeEscuro = al_map_rgb(29, 46, 30);
            ALLEGRO_COLOR verdeBase = al_map_rgb(55, 83, 47);
            ALLEGRO_COLOR verdeClaro = al_map_rgb(112, 132, 73);
            ALLEGRO_COLOR espinho = al_map_rgb(235, 218, 174);

            // Sombra na base
            al_draw_filled_ellipse(
                x + largura / 2,
                y + altura - 1,
                18, 3,
                al_map_rgba(30, 25, 18, 100)
            );

            // Braco esquerdo
            al_draw_filled_rounded_rectangle(
                x + 2, y + 11,
                x + 15, y + 27,
                3, 3, verdeEscuro
            );

            al_draw_filled_rectangle(
                x + 6, y + 13,
                x + 13, y + 25,
                verdeBase
            );

            // Braco direito
            al_draw_filled_rounded_rectangle(
                x + 25, y + 13,
                x + 38, y + 28,
                3, 3, verdeEscuro
            );

            al_draw_filled_rectangle(
                x + 27, y + 15,
                x + 34, y + 26,
                verdeBase
            );

            // Tronco principal mais largo
            al_draw_filled_rounded_rectangle(
                x + 11, y + 1,
                x + 29, y + altura,
                4, 4, verdeEscuro
            );

            // Face iluminada do tronco
            al_draw_filled_rectangle(
                x + 15, y + 3,
                x + 22, y + altura - 2,
                verdeBase
            );

            // Marcas verticais
            al_draw_line(
                x + 19, y + 5,
                x + 19, y + 13,
                verdeClaro, 2
            );

            al_draw_line(
                x + 19, y + 18,
                x + 19, y + 25,
                verdeClaro, 2
            );

            // Espinhos maiores no tronco
            al_draw_line(x + 12, y + 6, x + 5, y + 3, espinho, 2);
            al_draw_line(x + 12, y + 13, x + 5, y + 14, espinho, 2);
            al_draw_line(x + 12, y + 21, x + 6, y + 24, espinho, 2);

            al_draw_line(x + 28, y + 8, x + 35, y + 5, espinho, 2);
            al_draw_line(x + 28, y + 16, x + 35, y + 17, espinho, 2);
            al_draw_line(x + 28, y + 24, x + 35, y + 27, espinho, 2);

            // Espinhos nos bracos
            al_draw_line(x + 5, y + 12, x + 1, y + 8, espinho, 2);
            al_draw_line(x + 5, y + 21, x + 1, y + 24, espinho, 2);

            al_draw_line(x + 35, y + 15, x + 39, y + 11, espinho, 2);
            al_draw_line(x + 35, y + 23, x + 39, y + 27, espinho, 2);


        }


        else {

            // GRECIA: FRAGMENTO DE COLUNA DORICA COM ESPINHOS

            ALLEGRO_COLOR marmore = al_map_rgb(164, 158, 140);
            ALLEGRO_COLOR marmoreClaro = al_map_rgb(205, 197, 174);
            ALLEGRO_COLOR marmoreEscuro = al_map_rgb(103, 101, 91);

            ALLEGRO_COLOR espinho = al_map_rgb(75, 75, 68);
            ALLEGRO_COLOR ponta = al_map_rgb(130, 126, 110);

            ALLEGRO_COLOR sombra = al_map_rgba(25, 23, 20, 90);

            // Sombra
            al_draw_filled_ellipse(
                x + largura / 2,
                y + altura - 1,
                19, 2,
                sombra
            );

            // CORPO VERTICAL DA COLUNA
            al_draw_filled_rectangle(
                x + 12, y + 2,
                x + 28, y + 27,
                marmoreEscuro
            );

            al_draw_filled_rectangle(
                x + 14, y + 2,
                x + 26, y + 26,
                marmore
            );

            // SULCOS VERTICAIS
            for (int j = 0; j < 3; j++) {
                float sulcoX = x + 17 + j * 4;

                al_draw_line(
                    sulcoX, y + 5,
                    sulcoX, y + 24,
                    marmoreEscuro, 1.2
                );
            }

            // TOPO QUEBRADO
            al_draw_filled_triangle(
                x + 11, y + 4,
                x + 16, y - 1,
                x + 21, y + 4,
                marmoreClaro
            );

            al_draw_filled_triangle(
                x + 19, y + 4,
                x + 25, y,
                x + 29, y + 4,
                marmore
            );

            // FRAGMENTOS NA LATERAL SUPERIOR
            al_draw_filled_triangle(
                x + 12, y + 9,
                x + 7, y + 5,
                x + 14, y + 15,
                marmoreEscuro
            );

            al_draw_filled_triangle(
                x + 27, y + 11,
                x + 33, y + 6,
                x + 26, y + 17,
                marmoreEscuro
            );



            // ESPINHOS DA BASE - GRANDES E VOLTADOS PARA CIMA

            // Espinho inferior esquerdo: inclinado para cima
            al_draw_filled_triangle(
                x + 13, y + 26,
                x - 1, y + 10,
                x + 18, y + 23,
                espinho
            );

            // Espinho superior esquerdo: grande e pontudo
            al_draw_filled_triangle(
                x + 14, y + 23,
                x + 1, y + 3,
                x + 19, y + 25,
                espinho
            );

            // Espinho inferior direito: inclinado para cima
            al_draw_filled_triangle(
                x + 27, y + 26,
                x + 41, y + 10,
                x + 22, y + 23,
                espinho
            );

            // Espinho superior direito: grande e pontudo
            al_draw_filled_triangle(
                x + 26, y + 23,
                x + 39, y + 3,
                x + 21, y + 25,
                espinho
            );

            // Realces das pontas
            al_draw_line(
                x + 1, y + 10,
                x + 13, y + 23,
                ponta, 1.5
            );

            al_draw_line(
                x + 39, y + 10,
                x + 27, y + 23,
                ponta, 1.5
            );



            // RACHADURA CENTRAL
            al_draw_line(
                x + 21, y + 8,
                x + 18, y + 14,
                marmoreEscuro, 1
            );

            al_draw_line(
                x + 18, y + 14,
                x + 21, y + 18,
                marmoreEscuro, 1
            );
        }


           
    }
}
