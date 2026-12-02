#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <shlobj.h>
#include <stdbool.h>
#include <math.h>

#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_acodec.h>

#include "Interface.h"
#include "Cenario.h"
#include "Personagem.h"
#include "Objetos.h"


// ESTADOS DO JOGO
typedef enum {
    MENU,
    GAMEPLAY,
    PAUSA,
    QUESTIONARIO,
    TRANSICAO_FASE,
    DERROTA,
    VITORIA,
    JORNADA_INCOMPLETA
} EstadoJogo;

// ESTRUTURA DOS PROJETEIS DO CHEFE
typedef struct {
    float x, y;
    float velocidadeX, velocidadeY;
    bool ativo;
} ataqueChefe;

#define MAX_ATAQUES_CHEFE 5
#define MAX_FRAGMENTOS_TEMPORAIS 2

#define TAM_CAMINHO 1024

void obter_caminho_recorde(char* caminho, size_t tamanho) {
    char pastaAppData[TAM_CAMINHO];

    if (SHGetFolderPathA(NULL, CSIDL_APPDATA, NULL,
        SHGFP_TYPE_CURRENT, pastaAppData) != S_OK) {
        caminho[0] = '\0';
        return;
    }

    char pastaJogo[TAM_CAMINHO];

    snprintf(pastaJogo, sizeof(pastaJogo),
        "%s\\GuardiaoDoTempo", pastaAppData);

    // Cria a pasta caso ainda não exista.
    CreateDirectoryA(pastaJogo, NULL);

    snprintf(caminho, tamanho,
        "%s\\recorde.txt", pastaJogo);
}

int carregar_recorde() {
    FILE* arquivo = NULL;
    int recorde = 0;
    char caminho[TAM_CAMINHO];

    obter_caminho_recorde(caminho, sizeof(caminho));

    if (caminho[0] == '\0')
        return 0;

    if (fopen_s(&arquivo, caminho, "r") == 0 &&
        arquivo != NULL) {

        if (fscanf_s(arquivo, "%d", &recorde) != 1 ||
            recorde < 0) {
            recorde = 0;
        }

        fclose(arquivo);
    }

    return recorde;
}

void atualizar_recorde(int pontuacao, int* recorde) {
    if (pontuacao > *recorde) {
        FILE* arquivo = NULL;
        char caminho[TAM_CAMINHO];

        obter_caminho_recorde(caminho, sizeof(caminho));

        if (caminho[0] == '\0')
            return;

        if (fopen_s(&arquivo, caminho, "w") == 0 &&
            arquivo != NULL) {

            if (fprintf(arquivo, "%d", pontuacao) > 0) {
                *recorde = pontuacao;
            }

            fclose(arquivo);
        }
    }
}



void carregar_fase(
    int faseAtual,
    objetoInterativo objetosHistoricos[],
    plataforma plataformas[],
    obstaculo obstaculos[],
    float* chefeX,
    float* chefeY,
    float* larguraCenario
) {
    if (faseAtual == 1) {

        // FASE 1 - EGITO ANTIGO
        objetosHistoricos[0] = (objetoInterativo){
            770, 545, 30, 30,
            "Papiro com hieroglifos",
            "Os egípcios utilizavam os hieróglifos, um sistema de escrita formado por desenhos e símbolos que representavam palavras e sons. Eles registravam essas informações em monumentos e folhas de papiro, produzidas a partir de uma planta encontrada às margens do rio Nilo."
        };

        objetosHistoricos[1] = (objetoInterativo){
            1150, 205, 30, 30,
            "Vaso canopico",
            "Os egípcios acreditavam na vida após a morte e praticavam a mumificação para conservar os corpos.Durante esse processo, alguns órgãos eram retirados e guardados em recipientes especiais chamados vasos canópicos."
        };

        objetosHistoricos[2] = (objetoInterativo){
            1525, 425, 30, 30,
            "Miniatura de um shaduf",
            "O rio Nilo era essencial para a agricultura egípcia, pois suas cheias fertilizavam o solo. Para levar água até as plantações, os egípcios utilizavam o shaduf, um mecanismo que ajudava a elevar a água do rio."
        };

        // PLATAFORMAS DA FASE 1 - EGITO ANTIGO

        plataformas[0] = (plataforma){ 0,    520, 190, 25 };

        plataformas[1] = (plataforma){ 170,  430, 190, 25 };
        plataformas[2] = (plataforma){ 170,  610, 190, 25 };

        plataformas[3] = (plataforma){ 350,  520, 190, 25 };

        plataformas[4] = (plataforma){ 450,  340, 190, 25 };
        plataformas[5] = (plataforma){ 690,  250, 190, 25 };
        plataformas[6] = (plataforma){ 690,  580, 190, 25 };

        plataformas[7] = (plataforma){ 860,  490, 190, 25 };
        plataformas[8] = (plataforma){ 1030, 400, 190, 25 };
        plataformas[9] = (plataforma){ 1200, 550, 190, 25 };

        plataformas[10] = (plataforma){ 1370, 460, 190, 25 };
        plataformas[11] = (plataforma){ 1540, 370, 190, 25 };
        plataformas[12] = (plataforma){ 1710, 460, 190, 25 };
        plataformas[13] = (plataforma){ 1880, 570, 190, 25 };

        plataformas[14] = (plataforma){ 2050, 480, 350, 35 };


        // Plataformas adicionais: rotas alternativas elevadas

        plataformas[15] = (plataforma){ 900,  170, 150, 25 };
        plataformas[16] = (plataforma){ 1100, 240, 150, 25 };
        plataformas[17] = (plataforma){ 1300, 320, 150, 25 };

        plataformas[18] = (plataforma){ 1740, 290, 150, 25 };
        plataformas[19] = (plataforma){ 1950, 390, 150, 25 };
        
        
        // OBSTACULOS DA FASE 1 - EGITO ANTIGO

        // 1. Bloqueio de rota (obstaculo original)
        obstaculos[0] = (obstaculo){ 650, 480, 40, 30 };

        // 2. Desafio na rota elevada
        obstaculos[1] = (obstaculo){ 980, 140, 40, 30 };

        // 3. Desafio de salto próximo ao shaduf
        obstaculos[2] = (obstaculo){ 1450, 430, 40, 30 };

        // 4. Obstaculo de exploração
        obstaculos[3] = (obstaculo){ 1200, 520, 40, 30 };

        // 5. Obstaculo no percurso final
        obstaculos[4] = (obstaculo){ 1780, 430, 40, 30 };

        // 6. Desafio próximo ao chefe
        obstaculos[5] = (obstaculo){ 2110, 450, 40, 30 };


        *chefeX = 2335;
        *chefeY = 460;
        *larguraCenario = 2400;
    }
    else if (faseAtual == 2) {

        // FASE 2 - GRECIA ANTIGA
        objetosHistoricos[0] = (objetoInterativo){
            270, 560, 30, 30,
            "Amfora grega",
            "As ânforas eram vasos de cerâmica usados pelos gregos para armazenar e transportar produtos como vinho, azeite e alimentos. Eram importantes para o comércio e para o cotidiano da população."
        };

        objetosHistoricos[1] = (objetoInterativo){
            1150, 405, 30, 30,
            "Escudo hoplita",
            "Os hoplitas eram soldados da Grécia Antiga que utilizavam grandes escudos arredondados para se proteger durante as batalhas. Esses escudos também ajudavam a proteger os companheiros nas formações militares."
        };

        objetosHistoricos[2] = (objetoInterativo){
            1955, 490, 30, 30,
            "Pergaminho filosofico",
            "A filosofia foi muito importante na Grécia Antiga. Pensadores como Sócrates, Platão e Aristóteles refletiam sobre temas como conhecimento, justiça e sociedade, influenciando o pensamento até os dias atuais."
        };
        
        // PLATAFORMAS DA FASE 2 - GRECIA ANTIGA



        // INICIO - AREA DE BIFURCACAO

        plataformas[0] = (plataforma){ 0,    340, 190, 25 };

        plataformas[1] = (plataforma){ 190,  410, 170, 25 };
        plataformas[2] = (plataforma){ 190,  590, 190, 25 };

        plataformas[3] = (plataforma){ 390,  500, 170, 25 };


        // ROTA SUPERIOR E REENCONTRO

        plataformas[4] = (plataforma){ 390,  320, 150, 25 };
        plataformas[5] = (plataforma){ 570,  260, 170, 25 };

        plataformas[6] = (plataforma){ 700,  450, 170, 25 };


        // AREA CENTRAL - CAMINHOS CRUZADOS

        plataformas[7] = (plataforma){ 760,  170, 150, 25 };
        plataformas[8] = (plataforma){ 930,  270, 160, 25 };

        plataformas[9] = (plataforma){ 940,  510, 190, 25 };
        plataformas[10] = (plataforma){ 1130, 430, 170, 25 };


        // SEGUNDA AREA DE EXPLORACAO

        plataformas[11] = (plataforma){ 1160,  230, 150, 25 };
        plataformas[12] = (plataforma){ 1340,  300, 170, 25 };

        plataformas[13] = (plataforma){ 1370,  530, 190, 25 };
        plataformas[14] = (plataforma){ 1570,  440, 170, 25 };


        // TRECHO FINAL - ROTAS ALTERNATIVAS

        plataformas[15] = (plataforma){ 1600,  220, 150, 25 };
        plataformas[16] = (plataforma){ 1780,  290, 170, 25 };

        plataformas[17] = (plataforma){ 1800,  520, 190, 25 };
        plataformas[18] = (plataforma){ 2040,  430, 360, 25 };


        plataformas[19] = (plataforma){ 2020,  220, 150, 25 };
        plataformas[20] = (plataforma){ 2180,  300, 150, 25 };

        plataformas[21] = (plataforma){ 2180,  550, 180, 25 };
        plataformas[22] = (plataforma){ 2310,  470, 90, 35 };





        

        // OBSTACULOS - GRECIA
        obstaculos[0] = (obstaculo){ 710, 420, 40, 30 };
        obstaculos[1] = (obstaculo){ 970, 240, 40, 30 };
        obstaculos[2] = (obstaculo){ 1240, 400, 40, 30 };
        obstaculos[3] = (obstaculo){ 1450, 500, 40, 30 };
        obstaculos[4] = (obstaculo){ 1850, 490, 40, 30 };
        obstaculos[5] = (obstaculo){ 2110, 400, 40, 30 };


        *chefeX = 2335;
        *chefeY = 460;
        *larguraCenario = 2400;
    }
}

void trocar_fundo(int faseAtual, ALLEGRO_BITMAP** fundoAtual) {

    // Libera o fundo que estava carregado
    if (*fundoAtual != NULL) {
        al_destroy_bitmap(*fundoAtual);
        *fundoAtual = NULL;
    }

    // Carrega somente o fundo da fase atual
    if (faseAtual == 1) {
        *fundoAtual = al_load_bitmap( "assets/egito/fundo_egito.png");
    }
    else if (faseAtual == 2) {
        *fundoAtual = al_load_bitmap(
            "assets/grecia/fundo_grecia.png"
        );
    }

    if (*fundoAtual == NULL) {
        printf("Erro ao carregar o fundo da fase %d!\n", faseAtual);
    }
}

int main()
{
    //SOM AMBIENTE
    float volumeMusica = 0.5;

    ALLEGRO_AUDIO_STREAM* musicaMenu = NULL;
    ALLEGRO_AUDIO_STREAM* musicaEgito = NULL;
    ALLEGRO_AUDIO_STREAM* musicaGrecia = NULL;

    int musicaAtual = -1;

    // EFEITOS SONOROS
    ALLEGRO_SAMPLE* somPulo = NULL;
    ALLEGRO_SAMPLE* somDano = NULL;
    ALLEGRO_SAMPLE* somDisparo = NULL;

    // INICIALIZACAO DO ALLEGRO
    al_init();
    al_install_keyboard();
    al_install_mouse();
    al_init_primitives_addon();
    al_init_font_addon();
    al_init_ttf_addon();
    al_init_image_addon();

    // INICIALIZACAO DO AUDIO
    if (!al_install_audio()) {
        printf("ERRO: nao foi possivel inicializar o audio!\n");
    }

    if (!al_init_acodec_addon()) {
        printf("ERRO: nao foi possivel inicializar os codecs de audio!\n");
    }

    if (!al_reserve_samples(10)) {
        printf("ERRO: nao foi possivel reservar canais de audio!\n");
    }

    // CARREGA OS EFEITOS SONOROS
    somPulo = al_load_sample("assets/sons/pulo.wav");
    somDano = al_load_sample("assets/sons/dano.wav");
    somDisparo = al_load_sample("assets/sons/disparo.wav");

    if (!somPulo || !somDano || !somDisparo) {
        printf("Erro ao carregar um ou mais efeitos sonoros!\n");
    }

    // VERIFICA SE OS SONS FORAM CARREGADOS
    if (!somPulo || !somDano || !somDisparo) {
        printf("Erro ao carregar os efeitos sonoros!\n");
    }

    // JANELA: mantida em 1280 x 720
    ALLEGRO_DISPLAY* display = al_create_display(1280, 720);
    if (!display) return -1;

    // CARREGA SOMENTE O FUNDO DA FASE INICIAL
    ALLEGRO_BITMAP* fundoAtual = NULL;
    ALLEGRO_BITMAP* fundoMenu = NULL;

    fundoMenu = al_load_bitmap("assets/menu/fundo_menu.png");

    if (fundoMenu == NULL) {
        printf("Erro ao carregar o fundo do menu!\n");
    }

    // IMAGENS DOS OBJETOS HISTORICOS DO EGITO
    ALLEGRO_BITMAP* imagemPapiro = NULL;
    ALLEGRO_BITMAP* imagemVasoCanopico = NULL;
    ALLEGRO_BITMAP* imagemShaduf = NULL;

    // IMAGENS DOS OBJETOS HISTORICOS DA GRECIA
    ALLEGRO_BITMAP* imagemAnfora = NULL;
    ALLEGRO_BITMAP* imagemEscudo = NULL;
    ALLEGRO_BITMAP* imagemPergaminho = NULL;

    // SPRITE DA PERSONAGEM
    ALLEGRO_BITMAP* spriteIdle = NULL;
    ALLEGRO_BITMAP* spriteWalk = NULL;
    ALLEGRO_BITMAP* spriteJump = NULL;
    
    // SPRITES DO ANUBIS
    ALLEGRO_BITMAP* spriteAnubisIdle = NULL;
    ALLEGRO_BITMAP* spriteAnubisAttack = NULL;

    // SPRITES DO MINOTAURO
    ALLEGRO_BITMAP* spriteMinotauroIdle = NULL;
    ALLEGRO_BITMAP* spriteMinotauroAttack = NULL;

    // CONTROLE DA ANIMACAO IDLE DO ANUBIS
    int quadroAnubisIdle = 0;
    float tempoAnimacaoAnubisIdle = 0;
    // CONTROLE DA ANIMACAO DE ATAQUE DO ANUBIS
    bool anubisAtacando = false;
    float tempoAnimacaoAnubisAtaque = 0;

    // CONTROLE DA ANIMACAO IDLE DO MINOTAURO
    int quadroMinotauroIdle = 0;
    float tempoAnimacaoMinotauroIdle = 0;

    // CONTROLE DA ANIMACAO DE ATAQUE DO MINOTAURO
    bool minotauroAtacando = false;
    float tempoAnimacaoMinotauroAtaque = 0;

    trocar_fundo(1, &fundoAtual);

    // CARREGA OS OBJETOS HISTORICOS DO EGITO
    imagemPapiro = al_load_bitmap("assets/egito/objetos/papiro.png" );
    imagemVasoCanopico = al_load_bitmap("assets/egito/objetos/vaso_canopico.png");
    imagemShaduf = al_load_bitmap("assets/egito/objetos/shaduf.png");

    if (!imagemPapiro || !imagemVasoCanopico || !imagemShaduf) {
        printf("Erro ao carregar uma ou mais imagens dos objetos do Egito!\n");
    }


    // CARREGA OS OBJETOS HISTORICOS DA GRECIA
    imagemAnfora = al_load_bitmap("assets/grecia/Objetos/anfora.png");
    imagemEscudo = al_load_bitmap("assets/grecia/Objetos/escudo.png");
    imagemPergaminho = al_load_bitmap("assets/grecia/Objetos/pergaminho.png");

    if (!imagemAnfora || !imagemEscudo || !imagemPergaminho) {
        printf("Erro ao carregar uma ou mais imagens dos objetos da Grecia!\n");
    }


    // CARREGA SPRITE DA PERSONAGEM
    spriteIdle = al_load_bitmap(
        "assets/personagem/idle.png");

    if (spriteIdle == NULL) {
        printf("Erro ao carregar sprite da personagem!\n");
    }

    // CARREGA SPRITE DE CAMINHADA E PULO
    spriteWalk = al_load_bitmap( "assets/personagem/walk.png");

    if (spriteWalk == NULL) {
        printf("Erro ao carregar sprite de caminhada!\n");
    }

    spriteJump = al_load_bitmap("assets/personagem/jump.png");

    if (spriteJump == NULL) {
        printf("Erro ao carregar sprite Jump!\n");
    }

    // CARREGA OS SPRITES DO ANUBIS
    spriteAnubisIdle = al_load_bitmap("assets/egito/anubis/idle.png");
    spriteAnubisAttack = al_load_bitmap("assets/egito/anubis/attack.png");

    if (spriteAnubisIdle == NULL || spriteAnubisAttack == NULL) {
        printf("Erro ao carregar os sprites do Anubis!\n");
    }

    // CARREGA OS SPRITES DO MINOTAURO
    spriteMinotauroIdle = al_load_bitmap("assets/grecia/minotauro/idle.png");
    spriteMinotauroAttack = al_load_bitmap("assets/grecia/minotauro/attack.png");

    if (spriteMinotauroIdle == NULL || spriteMinotauroAttack == NULL) {
        printf("Erro ao carregar os sprites do Minotauro!\n");
    }

    ALLEGRO_FONT* fonte = al_load_ttf_font("arial.ttf", 22, 0);
    ALLEGRO_FONT* titulo = al_load_ttf_font("arial.ttf", 42, 0);
    if (!fonte) fonte = al_create_builtin_font();
    if (!titulo) titulo = fonte;

    // FONTES PERSONALIZADAS DO MENU
    ALLEGRO_FONT* tituloMenu = al_load_ttf_font(
        "assets/fontes/Uncial_Antiqua/UncialAntiqua-Regular.ttf",
        68, 0
    );

    ALLEGRO_FONT* fonteMenu = al_load_ttf_font(
        "assets/fontes/Cinzel/static/Cinzel-Bold.ttf",
        26, 0
    );

    // FONTES ALTERNATIVAS CASO OCORRA ERRO NO CARREGAMENTO
    if (tituloMenu == NULL) {
        printf("Erro ao carregar a fonte Uncial Antiqua!\n");
        tituloMenu = titulo;
    }

    if (fonteMenu == NULL) {
        printf("Erro ao carregar a fonte Cinzel!\n");
        fonteMenu = fonte;
    }

    // FONTES PERSONALIZADAS DO QUESTIONARIO
    ALLEGRO_FONT* tituloCinzel = al_load_ttf_font(
        "assets/fontes/Cinzel_Decorative/CinzelDecorative-Bold.ttf",
        28, 0
    );

    ALLEGRO_FONT* fonteCinzel = al_load_ttf_font(
        "assets/fontes/Cinzel/static/Cinzel-Regular.ttf",
        24, 0
    );

    // FONTES ALTERNATIVAS
    if (tituloCinzel == NULL) {
        printf("Erro ao carregar a fonte Cinzel Decorative!\n");
        tituloCinzel = titulo;
    }

    if (fonteCinzel == NULL) {
        printf("Erro ao carregar a fonte Cinzel!\n");
        fonteCinzel = fonte;
    }

    ALLEGRO_EVENT_QUEUE* fila = al_create_event_queue();
    ALLEGRO_TIMER* timer = al_create_timer(1.0 / 60);

    al_register_event_source(fila, al_get_keyboard_event_source());
    al_register_event_source(fila, al_get_mouse_event_source());
    al_register_event_source(fila, al_get_display_event_source(display));
    al_register_event_source(fila, al_get_timer_event_source(timer));
    al_start_timer(timer);

    // ESTADO E CONTROLE DAS TELAS
    EstadoJogo estado = MENU;
    bool jogoEmExecucao = true;
    bool redesenhar = true;

    // BOTOES
    float botaoX = 490;
    float botaoLargura = 300;
    float botaoAltura = 60;

   

    // VARIAVEIS DA GAMEPLAY (valores originais da equipe)
    float posicaoX = 50;
    float posicaoY = 300;
    float velocidadeHorizontal = 4;
    float velocidadeVertical = 0;
    float gravidade = 0.5;
    float larguraPersonagem = 30;
    float alturaPersonagem = 40;
    
    // ANIMACAO IDLE DA PERSONAGEM
    int quadroIdle = 0;
    float tempoAnimacaoIdle = 0;
    // ANIMACAO WALK DA PERSONAGEM
    int quadroWalk = 0;
    bool personagemAndando = false;
    bool olhandoEsquerda = false;
    float tempoAnimacaoWalk = 0;
    // ANIMACAO JUMP DA PERSONAGEM
    int quadroJump = 0;
    float tempoAnimacaoJump = 0;

    // OBJETOS HISTORICOS
    objetoInterativo objetosEgito[3];
    objetoInterativo objetosGrecia[3];

    bool objetosEncontrados[3] = { false, false, false };

    // CHEFE FINAL - ANUBIS
    float chefeX = 2335;
    float chefeY = 460;
    float larguraChefe = 30;
    float alturaChefe = 40;

    bool chefeDesbloqueado = false;
    bool pertoDoChefe = false;
    bool mostrarDialogoChefe = false;

    // ATAQUES DO CHEFE
    ataqueChefe ataquesChefe[MAX_ATAQUES_CHEFE] = { 0 };

    float tempoAtaqueChefe = 0;
    float intervaloAtaqueChefe = 1.5;

    float velocidadeAtaqueChefe = 3.0;
    
    // CHEFE FINAL - MINOTAURO
    float minotauroX = 2335;
    float minotauroY = 460;
    float larguraMinotauro = 30;
    float alturaMinotauro = 40;

    int objetoAtual = -1;

    bool mostrarInformacao = false;
    bool pertoDoObjeto = false;

    // PERGUNTAS DO CHEFE FINAL
    char perguntas[4][200] = {
        "Qual era o nome do sistema de escrita egipcio?",
        "Para que serviam os vasos canopicos?",
        "Por que o rio Nilo era importante?",
        "Qual era a funcao do shaduf?"
    };

    // ALTERNATIVAS DAS PERGUNTAS
    char alternativas[4][3][120] = {
        {
            "Alfabeto romano",
            "Hieroglifos",
            "Escrita medieval"
        },
        {
            "Guardar alimentos",
            "Armazenar agua",
            "Guardar orgaos retirados na mumificacao"
        },
        {
            "Deixar o solo fertil para a agricultura",
            "Construir apenas barcos",
            "Impedir o crescimento das plantacoes"
        },
        {
            "Escrever simbolos religiosos",
            "Elevar agua para irrigar as plantacoes",
            "Construir piramides"
        }
    };

    // INDICE DA ALTERNATIVA CORRETA
    int respostasCorretas[4] = { 1, 2, 0, 1 };



    // PERGUNTAS DA GRECIA ANTIGA
    char perguntasGrecia[4][200] = {
        "Para que serviam as amforas gregas?",
        "Quais produtos eram armazenados nas anforas?",
        "Para que os hoplitas utilizavam seus escudos?",
        "Quais eram importantes filosofos da Grecia Antiga?"
    };

    // ALTERNATIVAS DAS PERGUNTAS DA GRECIA
    char alternativasGrecia[4][3][120] = {
        {
            "Armazenar e transportar produtos",
            "Proteger soldados nas batalhas",
            "Realizar competicoes esportivas"
        },
        {
            "Apenas armas e ferramentas",
            "Vinho, azeite e alimentos",
            "Somente roupas e tecidos"
        },
        {
            "Transportar agua pelos campos",
            "Armazenar alimentos",
            "Proteger-se durante as batalhas"
        },
        {
            "Socrates, Platao e Aristoteles",
            "Zeus, Poseidon e Hades",
            "Homero, Aquiles e Heitor"
        }
    };

    // RESPOSTAS CORRETAS DA GRECIA
    int respostasCorretasGrecia[4] = { 0, 1, 2, 0 };


    int perguntaAtual = 0;


    // CAMERA E CENARIO
    float cameraX = 0;
    float larguraCenario = 2400;

    int pontuacao = 0;
    int vidas = 5;
    int recorde = carregar_recorde();
    int faseAtual = 1; // 1 = Egito, 2 = Grecia
    int fragmentosTemporais = 0;
    bool invulneravel = false;
    float tempoInvulneravel = 0;
    bool personagemVisivel = true;
    bool derrota = false;
    bool estaNoChao = false;
    bool personagemPulando = false;

    // PLATAFORMAS EGITO ANTIGO
    plataforma plataformasEgito[20];

    // PLATAFORMAS DA GRECIA ANTIGA
    plataforma plataformasGrecia[23];

    int qtdPlataformas = 20;

    // OBSTACULOS EGITO ANTIGO
    obstaculo obstaculosEgito[6];

    // OBSTACULOS DA GRECIA ANTIGA
    obstaculo obstaculosGrecia[6];

    // DADOS ATIVOS DA FASE
    objetoInterativo* objetosHistoricos = objetosEgito;
    plataforma* plataformas = plataformasEgito;
    obstaculo* obstaculos = obstaculosEgito;

    // CARREGA OS DADOS INICIAIS DO EGITO
    carregar_fase(
        faseAtual,
        objetosHistoricos,
        plataformas,
        obstaculos,
        &chefeX,
        &chefeY,
        &larguraCenario
    );

    int qtdObstaculos = 6;

    bool obstaculosSuperados[6] = { false };

    // Reinicia apenas os dados da partida
    // (mantem plataformas, obstaculos e configuracoes originais)

        #define REINICIAR_PARTIDA() do { \
            posicaoX = 50; \
            posicaoY = 300; \
            velocidadeVertical = 0; \
            cameraX = 0; \
            vidas = 5; \
            pontuacao = 0; \
            fragmentosTemporais = 0; \
            faseAtual = 1; \
            qtdPlataformas = 20; \
            trocar_fundo(faseAtual, &fundoAtual);\
            objetosHistoricos = objetosEgito; \
            plataformas = plataformasEgito; \
            obstaculos = obstaculosEgito; \
            carregar_fase( \
                faseAtual, \
                objetosHistoricos, \
                plataformas, \
                obstaculos, \
                &chefeX, \
                &chefeY, \
                &larguraCenario \
            ); \
            qtdObstaculos = 6; \
            for (int i = 0; i < 6; i++) { \
            obstaculosSuperados[i] = false; \
            } \
            invulneravel = false; \
            tempoInvulneravel = 0; \
            personagemVisivel = true; \
            derrota = false; \
            estaNoChao = false; \
            mostrarInformacao = false; \
            pertoDoObjeto = false; \
            objetosEncontrados[0] = false; \
            objetosEncontrados[1] = false; \
            objetosEncontrados[2] = false; \
            chefeDesbloqueado = false; \
            pertoDoChefe = false; \
            mostrarDialogoChefe = false; \
            objetoAtual = -1; \
            perguntaAtual = 0; \
            tempoAtaqueChefe = 0; \
            for (int i = 0; i < MAX_ATAQUES_CHEFE; i++) { \
            ataquesChefe[i].ativo = false; \
            } \
        } while (0)


    while (jogoEmExecucao) {
        ALLEGRO_EVENT evento;
        al_wait_for_event(fila, &evento);

        if (evento.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
            jogoEmExecucao = false;
        }

        // TECLAS: pulo, pausa e retorno ao menu
        if (evento.type == ALLEGRO_EVENT_KEY_DOWN) {




            // ATALHO PROVISORIO DE TESTE - FASE 2
            if (evento.keyboard.keycode == ALLEGRO_KEY_F2) {

                // Seleciona a Grecia
                faseAtual = 2;

                // Reinicia os dados da partida para o teste
                posicaoX = 50;
                posicaoY = 300;
                velocidadeVertical = 0;
                cameraX = 0;

                vidas = 5;
                pontuacao = 0;
                fragmentosTemporais = 0;

                // Ativa os dados da fase 2
                qtdPlataformas = 20;
                qtdObstaculos = 6;

                objetosHistoricos = objetosGrecia;
                plataformas = plataformasGrecia;
                obstaculos = obstaculosGrecia;

                // Carrega cenário, objetos e chefe da Grécia
                carregar_fase(
                    faseAtual,
                    objetosHistoricos,
                    plataformas,
                    obstaculos,
                    &chefeX,
                    &chefeY,
                    &larguraCenario
                );

                // Troca o fundo
                trocar_fundo(faseAtual, &fundoAtual);

                // Reinicia os objetos históricos
                for (int i = 0; i < 3; i++) {
                    objetosEncontrados[i] = false;
                }

                // Reinicia os obstáculos
                for (int i = 0; i < 6; i++) {
                    obstaculosSuperados[i] = false;
                }

                // Reinicia o estado do chefe
                chefeDesbloqueado = false;
                pertoDoChefe = false;
                mostrarDialogoChefe = false;

                // Reinicia os ataques
                tempoAtaqueChefe = 0;

                for (int i = 0; i < MAX_ATAQUES_CHEFE; i++) {
                    ataquesChefe[i].ativo = false;
                }

                // Reinicia controles e interações
                invulneravel = false;
                tempoInvulneravel = 0;
                personagemVisivel = true;
                derrota = false;
                estaNoChao = false;

                mostrarInformacao = false;
                pertoDoObjeto = false;
                objetoAtual = -1;
                perguntaAtual = 0;

                // Entra diretamente na gameplay
                estado = GAMEPLAY;
            }




            if (estado == GAMEPLAY) {
                if ((evento.keyboard.keycode == ALLEGRO_KEY_SPACE ||
                    evento.keyboard.keycode == ALLEGRO_KEY_UP ||
                    evento.keyboard.keycode == ALLEGRO_KEY_W) && estaNoChao && !mostrarInformacao) { // NÃO VAI PULAR ENQUANTO ESTIVER LENDO
                    velocidadeVertical = -10;
                    estaNoChao = false;

                    personagemPulando = true;
                    quadroJump = 0;
                    tempoAnimacaoJump = 0;

                    // SOM DE PULO
                    if (somPulo != NULL) {
                        al_play_sample(somPulo, 1.0, 0.0, 1.0,
                            ALLEGRO_PLAYMODE_ONCE, NULL);
                    }
                }

                if (evento.keyboard.keycode == ALLEGRO_KEY_ESCAPE)
                    estado = PAUSA;

                //TECLA DE INTERAÇÃO. ATUALMENTE ESTÁ NO E. APERTAR E DE NOVO FECHA A CAIXA
                if (evento.keyboard.keycode == ALLEGRO_KEY_E) {
                    if (mostrarInformacao) {
                        mostrarInformacao = false;

                        // Marca o objeto como encontrado
                        if (objetoAtual != -1) {
                            objetosEncontrados[objetoAtual] = true;
                            pontuacao += 100;
                        }

                        objetoAtual = -1;
                    }
                    else if (mostrarDialogoChefe) {
                        mostrarDialogoChefe = false;
                        perguntaAtual = 0;
                        estado = QUESTIONARIO;
                    }
                    else if (pertoDoChefe && chefeDesbloqueado) {
                        mostrarDialogoChefe = true;
                    }
                    else if (pertoDoObjeto) {
                        mostrarInformacao = true;
                    }
                    
                }
            }

            else if (estado == QUESTIONARIO) {

                int alternativaEscolhida = -1;

                if (evento.keyboard.keycode == ALLEGRO_KEY_1)
                    alternativaEscolhida = 0;

                else if (evento.keyboard.keycode == ALLEGRO_KEY_2)
                    alternativaEscolhida = 1;

                else if (evento.keyboard.keycode == ALLEGRO_KEY_3)
                    alternativaEscolhida = 2;

                if (alternativaEscolhida != -1) {

                    // RESPOSTA CORRETA
                    int respostaCorretaAtual;

                    if (faseAtual == 1) {
                        respostaCorretaAtual = respostasCorretas[perguntaAtual];
                    }
                    else {
                        respostaCorretaAtual = respostasCorretasGrecia[perguntaAtual];
                    }

                    if (alternativaEscolhida == respostaCorretaAtual) {

                        perguntaAtual++;

                        // ACERTOU AS QUATRO PERGUNTAS
                        if (perguntaAtual >= 4) {

                            pontuacao += 200;

                            // GANHA UM FRAGMENTO TEMPORAL AO CONCLUIR A FASE
                            if (fragmentosTemporais < MAX_FRAGMENTOS_TEMPORAIS) {
                                fragmentosTemporais++;
                            }

                            if (faseAtual == 1) {

                                // AVANCA DO EGITO PARA A GRECIA
                                faseAtual = 2;
                                qtdPlataformas = 20;
                                // TROCA O FUNDO DO EGITO PELO FUNDO DA GRECIA
                                trocar_fundo(faseAtual, &fundoAtual);

                                // TROCA OS DADOS ATIVOS PARA A GRECIA
                                objetosHistoricos = objetosGrecia;
                                plataformas = plataformasGrecia;
                                obstaculos = obstaculosGrecia;
                                qtdObstaculos = 6;

                                carregar_fase(
                                    faseAtual,
                                    objetosHistoricos,
                                    plataformas,
                                    obstaculos,
                                    &chefeX,
                                    &chefeY,
                                    &larguraCenario
                                );

                                // REINICIA OS OBJETOS DA NOVA FASE
                                objetosEncontrados[0] = false;
                                objetosEncontrados[1] = false;
                                objetosEncontrados[2] = false;

                                // REINICIA O ESTADO DO CHEFE
                                chefeDesbloqueado = false;
                                pertoDoChefe = false;
                                mostrarDialogoChefe = false;

                                // REINICIA OS ATAQUES DO CHEFE
                                tempoAtaqueChefe = 0;

                                for (int i = 0; i < MAX_ATAQUES_CHEFE; i++) {
                                    ataquesChefe[i].ativo = false;
                                }

                                // REPOSICIONA O PERSONAGEM
                                posicaoX = 50;
                                posicaoY = 300;
                                velocidadeVertical = 0;
                                cameraX = 0;

                                // REINICIA CONTROLES DA FASE
                                objetoAtual = -1;
                                perguntaAtual = 0;
                                mostrarInformacao = false;
                                pertoDoObjeto = false;

                                for (int i = 0; i < 6; i++) {
                                    obstaculosSuperados[i] = false;
                                }
                               
                                invulneravel = false;
                                tempoInvulneravel = 0;
                                personagemVisivel = true;
                                estaNoChao = false;

                                estado = TRANSICAO_FASE;
                            }

                            else {
                                // FINALIZOU AS DUAS FASES
                                atualizar_recorde(pontuacao, &recorde);

                                // VERIFICA SE CUMPRIU OS REQUISITOS PARA A VITORIA
                                if (pontuacao >= 800 && vidas >= 2 && fragmentosTemporais == 2) {
                                    estado = VITORIA;
                                }
                                else {
                                    estado = JORNADA_INCOMPLETA;
                                }
                            }
                        }
                    }

                    // RESPOSTA ERRADA
                    else {
                        vidas--;

                        if (vidas <= 0) {
                            atualizar_recorde(pontuacao, &recorde);
                            estado = DERROTA;
                        }
                    }
                }
            }

            else if (estado == PAUSA &&
                evento.keyboard.keycode == ALLEGRO_KEY_ESCAPE) {
                estado = GAMEPLAY;
            }
            else if (estado == TRANSICAO_FASE &&
                evento.keyboard.keycode == ALLEGRO_KEY_ENTER) {
                estado = GAMEPLAY;
                }
        }


        // CLIQUES DOS BOTOES
        if (evento.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN) {
            int mx = evento.mouse.x;
            int my = evento.mouse.y;

            if (estado == MENU) {

                if (clicou_botao(mx, my, 498, 468, 44, 44)) {
                    volumeMusica -= 0.1;
                    if (volumeMusica < 0.0)
                        volumeMusica = 0.0;
                }
                else if (clicou_botao(mx, my, 738, 468, 44, 44)) {
                    volumeMusica += 0.1;
                    if (volumeMusica > 1.0)
                        volumeMusica = 1.0;
                }


                else if (clicou_botao(mx, my, botaoX, 250, botaoLargura, botaoAltura)) {
                    REINICIAR_PARTIDA();
                    estado = GAMEPLAY;
                }
                else if (clicou_botao(mx, my, botaoX, 340, botaoLargura, botaoAltura)) {
                    jogoEmExecucao = false;
                }
            }

            else if (estado == PAUSA) {

                if (clicou_botao(mx, my,
                    botaoX + botaoLargura / 4 - 62.5,
                    480, 45, 45)) {

                    volumeMusica -= 0.1;
                    if (volumeMusica < 0.0)
                        volumeMusica = 0.0;
                }
                else if (clicou_botao(mx, my,
                    botaoX + 3 * botaoLargura / 4 + 17.5,
                    480, 45, 45)) {

                    volumeMusica += 0.1;
                    if (volumeMusica > 1.0)
                        volumeMusica = 1.0;
                }
                else if (clicou_botao(mx, my, botaoX, 300, botaoLargura, botaoAltura)) {
                    estado = GAMEPLAY;
                }
                else if (clicou_botao(mx, my, botaoX, 390, botaoLargura, botaoAltura)) {
                    estado = MENU;
                }
            }

            else if (estado == DERROTA) {
                if (clicou_botao(mx, my, botaoX, 350, botaoLargura, botaoAltura)) {
                    REINICIAR_PARTIDA();
                    estado = GAMEPLAY;
                }
                else if (clicou_botao(mx, my, botaoX, 440, botaoLargura, botaoAltura)) {
                    estado = MENU;
                }
            }

            else if (estado == VITORIA || estado == JORNADA_INCOMPLETA) {
                if (clicou_botao(mx, my, botaoX, 500, botaoLargura, botaoAltura)) {
                    REINICIAR_PARTIDA();
                    estado = GAMEPLAY;
                }
                else if (clicou_botao(mx, my, botaoX, 590, botaoLargura, botaoAltura)) {
                    estado = MENU;
                }
            }
        }


        // ATUALIZACAO DA GAMEPLAY: roda somente durante a partida
        if (evento.type == ALLEGRO_EVENT_TIMER && estado == GAMEPLAY) {
            // IMPEDIR MOVIMENTOS APOS DERROTA
            if (!derrota) {
                // TEMPORIZADOR DE INVULNERABILIDADE
                if (invulneravel) {
                    tempoInvulneravel += 1.0 / 60;
                    personagemVisivel = ((int)(tempoInvulneravel * 10) % 2 == 0);

                    if (tempoInvulneravel >= 2.0) {
                        invulneravel = false;
                        tempoInvulneravel = 0;
                        personagemVisivel = true;
                    }
                }

                // CONTROLA A DURACAO DA ANIMACAO DE ATAQUE
                if (anubisAtacando) {

                    tempoAnimacaoAnubisAtaque += 1.0 / 60.0;

                    if (tempoAnimacaoAnubisAtaque >= 0.8) {
                        anubisAtacando = false;
                        tempoAnimacaoAnubisAtaque = 0;
                    }
                }

                // CONTROLA A DURACAO DO ATAQUE DO MINOTAURO
                if (minotauroAtacando) {

                    tempoAnimacaoMinotauroAtaque += 1.0 / 60.0;

                    if (tempoAnimacaoMinotauroAtaque >= 0.8) {
                        minotauroAtacando = false;
                        tempoAnimacaoMinotauroAtaque = 0;
                    }
                }

                // ANIMACAO IDLE DO ANUBIS
                if (faseAtual == 1) {

                    tempoAnimacaoAnubisIdle += 1.0 / 60.0;

                    if (tempoAnimacaoAnubisIdle >= 0.7) {
                        quadroAnubisIdle = (quadroAnubisIdle + 1) % 2;
                        tempoAnimacaoAnubisIdle = 0;
                    }
                }

                // ANIMACAO IDLE DO MINOTAURO
                if (faseAtual == 2) {

                    tempoAnimacaoMinotauroIdle += 1.0 / 60.0;

                    if (tempoAnimacaoMinotauroIdle >= 0.7) {
                        quadroMinotauroIdle = (quadroMinotauroIdle + 1) % 2;
                        tempoAnimacaoMinotauroIdle = 0;
                    }
                }

                // ATAQUES DO CHEFE
                if (chefeDesbloqueado && !mostrarInformacao && !mostrarDialogoChefe) {

                    // CONTROLA O INTERVALO ENTRE OS DISPAROS
                    tempoAtaqueChefe += 1.0 / 60.0;

                    if (tempoAtaqueChefe >= intervaloAtaqueChefe) {

                        // PROCURA UM ESPACO LIVRE PARA O NOVO PROJETIL
                        for (int i = 0; i < MAX_ATAQUES_CHEFE; i++) {

                            if (!ataquesChefe[i].ativo) {

                                // CALCULA A DIRECAO DO JOGADOR
                                float dx = (posicaoX + larguraPersonagem / 2) -
                                    (chefeX + larguraChefe / 2);

                                float dy = (posicaoY + alturaPersonagem / 2) -
                                    (chefeY + alturaChefe / 2);

                                float distancia = sqrtf(dx * dx + dy * dy);

                                // CRIA O PROJETIL
                                if (distancia > 0) {

                                    ataquesChefe[i].x = chefeX + larguraChefe / 2 - 9;
                                    ataquesChefe[i].y = chefeY + alturaChefe / 2 - 9;

                                    ataquesChefe[i].velocidadeX =
                                        (dx / distancia) * velocidadeAtaqueChefe;

                                    ataquesChefe[i].velocidadeY =
                                        (dy / distancia) * velocidadeAtaqueChefe;

                                    ataquesChefe[i].ativo = true;

                                    // SOM DE DISPARO DO CHEFE
                                    if (somDisparo != NULL) {
                                        al_play_sample(somDisparo, 1.0, 0.0, 1.0,
                                            ALLEGRO_PLAYMODE_ONCE, NULL);
                                    }

                                    // INICIA A ANIMACAO DE ATAQUE DO CHEFE
                                    if (faseAtual == 1) {
                                        anubisAtacando = true;
                                        tempoAnimacaoAnubisAtaque = 0;
                                    }
                                    else if (faseAtual == 2) {
                                        minotauroAtacando = true;
                                        tempoAnimacaoMinotauroAtaque = 0;
                                    }
                                }

                                tempoAtaqueChefe = 0;
                                break;
                            }
                        }
                    }
                }

                // MOVIMENTACAO E COLISAO DOS ATAQUES DO CHEFE
                for (int i = 0; i < MAX_ATAQUES_CHEFE; i++) {

                    if (ataquesChefe[i].ativo) {

                        // MOVIMENTA O PROJETIL
                        ataquesChefe[i].x += ataquesChefe[i].velocidadeX;
                        ataquesChefe[i].y += ataquesChefe[i].velocidadeY;

                        // REMOVE PROJETEIS QUE SAIRAM DO CENARIO
                        if (ataquesChefe[i].x < 0 ||
                            ataquesChefe[i].x > larguraCenario ||
                            ataquesChefe[i].y < -20 ||
                            ataquesChefe[i].y > 740) {

                            ataquesChefe[i].ativo = false;
                        }

                        // VERIFICA COLISAO COM O PERSONAGEM
                        else if (
                            posicaoX + larguraPersonagem > ataquesChefe[i].x &&
                            posicaoX < ataquesChefe[i].x + 18 &&
                            posicaoY + alturaPersonagem > ataquesChefe[i].y &&
                            posicaoY < ataquesChefe[i].y + 18) {

                            // O PROJETIL DESAPARECE AO ATINGIR O PERSONAGEM
                            ataquesChefe[i].ativo = false;

                            if (!invulneravel) {

                                vidas--;
                                // SOM DE DANO
                                if (somDano != NULL) {
                                    al_play_sample(somDano, 1.0, 0.0, 1.0,
                                        ALLEGRO_PLAYMODE_ONCE, NULL);
                                }
                                pontuacao -= 100;

                                if (pontuacao < 0) {
                                    pontuacao = 0;
                                }

                                // ATIVA A INVULNERABILIDADE
                                invulneravel = true;
                                tempoInvulneravel = 0;
                                personagemVisivel = true;

                                // RETORNA O PERSONAGEM AO INICIO
                                posicaoX = 50;
                                posicaoY = 300;
                                velocidadeVertical = 0;
                                cameraX = 0;
                            }
                        }
                    }
                }

          
                if (!mostrarInformacao && !mostrarDialogoChefe) {  // BLOQUEIA TODA MOVIMENTAÇÃO DO PERSONAGEM CASO A CAIXA DE TEXTO ESTIVER ABERTA
                // MOVIMENTACAO PERSONAGEM
                ALLEGRO_KEYBOARD_STATE teclado;
                al_get_keyboard_state(&teclado);


                // CONTROLE DAS TECLAS DE MOVIMENTO
                bool teclaEsquerda =
                    al_key_down(&teclado, ALLEGRO_KEY_A) ||
                    al_key_down(&teclado, ALLEGRO_KEY_LEFT);

                bool teclaDireita =
                    al_key_down(&teclado, ALLEGRO_KEY_D) ||
                    al_key_down(&teclado, ALLEGRO_KEY_RIGHT);

                // IDENTIFICA A DIRECAO DA PERSONAGEM
                if (teclaEsquerda && !teclaDireita) {
                    olhandoEsquerda = true;
                }
                else if (teclaDireita && !teclaEsquerda) {
                    olhandoEsquerda = false;
                }

                // MOVIMENTACAO HORIZONTAL
                if (teclaEsquerda && !teclaDireita) {
                    posicaoX -= velocidadeHorizontal;
                }
                else if (teclaDireita && !teclaEsquerda) {
                    posicaoX += velocidadeHorizontal;
                }

                // VERIFICA SE A PERSONAGEM ESTA CAMINHANDO
                personagemAndando =
                    (teclaEsquerda || teclaDireita) && estaNoChao && !personagemPulando;


                // ANIMACAO JUMP
                if (personagemPulando) {

                    tempoAnimacaoJump += 1.0 / 60.0;

                    // MANTEM A POSE DE PREPARACAO POR UM BREVE INSTANTE
                    if (quadroJump == 0 && tempoAnimacaoJump >= 0.10) {
                        quadroJump = 1;
                        tempoAnimacaoJump = 0;
                    }
                }
                else if (quadroJump == 2) {

                    // POSE DE ATERRISSAGEM
                    tempoAnimacaoJump += 1.0 / 60.0;

                    if (tempoAnimacaoJump >= 0.15) {
                        quadroJump = 0;
                        tempoAnimacaoJump = 0;
                    }
                }

                // ANIMACAO WALK
                if (personagemAndando) {

                    tempoAnimacaoWalk += 1.0 / 60.0;

                    if (tempoAnimacaoWalk >= 0.12) {
                        quadroWalk = (quadroWalk + 1) % 4;
                        tempoAnimacaoWalk = 0;
                    }

                    // REINICIA A ANIMACAO IDLE
                    quadroIdle = 0;
                    tempoAnimacaoIdle = 0;
                }
                else {

                    // REINICIA A ANIMACAO WALK
                    quadroWalk = 0;
                    tempoAnimacaoWalk = 0;

                    // ANIMACAO IDLE
                    if (estaNoChao) {

                        tempoAnimacaoIdle += 1.0 / 60.0;

                        if (tempoAnimacaoIdle >= 0.7) {
                            quadroIdle = (quadroIdle == 0) ? 1 : 0;
                            tempoAnimacaoIdle = 0;
                        }
                    }
                    else {
                        quadroIdle = 0;
                        tempoAnimacaoIdle = 0;
                    }
                }


                // VERIFICA PROXIMIDADE DOS OBJETOS HISTORICOS
                pertoDoObjeto = false;
                objetoAtual = -1;

                for (int i = 0; i < 3; i++) {

                    if (!objetosEncontrados[i] &&
                        posicaoX + larguraPersonagem >= objetosHistoricos[i].x - 40 &&
                        posicaoX <= objetosHistoricos[i].x + objetosHistoricos[i].largura + 40 &&
                        posicaoY + alturaPersonagem >= objetosHistoricos[i].y - 30 &&
                        posicaoY <= objetosHistoricos[i].y + objetosHistoricos[i].altura + 30) {

                        pertoDoObjeto = true;
                        objetoAtual = i;
                        break;
                    }
                }

                // VERIFICA SE OS TRES OBJETOS FORAM ENCONTRADOS
                chefeDesbloqueado =
                    objetosEncontrados[0] &&
                    objetosEncontrados[1] &&
                    objetosEncontrados[2];

                // VERIFICA A PROXIMIDADE DO ANUBIS
                pertoDoChefe = false;

                if (chefeDesbloqueado &&
                    posicaoX + larguraPersonagem >= chefeX - 40 &&
                    posicaoX <= chefeX + larguraChefe + 40 &&
                    posicaoY + alturaPersonagem >= chefeY - 30 &&
                    posicaoY <= chefeY + alturaChefe + 30) {

                    pertoDoChefe = true;
                }

                // GRAVIDADE E MOVIMENTO VERTICAL
                float posicaoYAnterior = posicaoY;
                estaNoChao = false;
                velocidadeVertical += gravidade;
                posicaoY += velocidadeVertical;

                // COLISAO COM PLATAFORMAS
                for (int i = 0; i < qtdPlataformas; i++) {
                    if (velocidadeVertical > 0 &&
                        posicaoYAnterior + alturaPersonagem <= plataformas[i].y &&
                        posicaoY + alturaPersonagem >= plataformas[i].y &&
                        posicaoX + larguraPersonagem > plataformas[i].x &&
                        posicaoX < plataformas[i].x + plataformas[i].largura) {
                        posicaoY = plataformas[i].y - alturaPersonagem;
                        velocidadeVertical = 0;
                        estaNoChao = true;
                    }
                }

                //DETECTA ATERRIZAGEM
                if (personagemPulando && estaNoChao) {
                    personagemPulando = false;
                    quadroJump = 2;
                    tempoAnimacaoJump = 0;
                }

                // PERDE VIDA AO CAIR DA TELA
                if (posicaoY > 720) {
                    if (!invulneravel) {
                        vidas--;

                        // SOM DE DANO
                        if (somDano != NULL) {
                            al_play_sample(somDano, 1.0, 0.0, 1.0,
                                ALLEGRO_PLAYMODE_ONCE, NULL);
                        }
                        pontuacao -= 100;

                        if (pontuacao < 0) {
                            pontuacao = 0;
                        }

                        invulneravel = true;
                        tempoInvulneravel = 0;
                    }

                    posicaoX = 50;
                    posicaoY = 300;
                    velocidadeVertical = 0;
                    cameraX = 0;
                }

                // COLISAO COM OBSTACULO
                for (int i = 0; i < qtdObstaculos; i++) {
                    if (!invulneravel &&
                        posicaoX + larguraPersonagem > obstaculos[i].x &&
                        posicaoX < obstaculos[i].x + obstaculos[i].largura &&
                        posicaoY + alturaPersonagem > obstaculos[i].y &&
                        posicaoY < obstaculos[i].y + obstaculos[i].altura) {
                        vidas--;
                        // SOM DE DANO
                        if (somDano != NULL) {
                            al_play_sample(somDano, 1.0, 0.0, 1.0,
                                ALLEGRO_PLAYMODE_ONCE, NULL);
                        }
                        pontuacao -= 100;

                        if (pontuacao < 0) {
                            pontuacao = 0;
                        }

                        invulneravel = true;
                        posicaoX = 50;
                        posicaoY = 300;
                        velocidadeVertical = 0;
                        cameraX = 0;
                    }
                }
                // GANHA PONTOS AO SUPERAR O OBSTACULO
                for (int i = 0; i < qtdObstaculos; i++) {
                    if (!obstaculosSuperados[i] &&
                        posicaoX > obstaculos[i].x + obstaculos[i].largura) {

                        pontuacao += 50;
                        obstaculosSuperados[i] = true;
                    }
                }

                // PERDA DE VIDAS
                if (vidas <= 0) {
                    derrota = true;

                    atualizar_recorde(pontuacao, &recorde);

                    estado = DERROTA;
                }

                // LIMITES DA TELA
                if (posicaoX < 0) posicaoX = 0;
                if (posicaoX + larguraPersonagem > larguraCenario)
                    posicaoX = larguraCenario - larguraPersonagem;

                // MOVIMENTACAO DA CAMERA
                float cameraFoco = posicaoX + larguraPersonagem / 2 - 640;
                if (cameraFoco < 0) cameraFoco = 0;
                if (cameraFoco > larguraCenario - 1280)
                    cameraFoco = larguraCenario - 1280;
                cameraX += (cameraFoco - cameraX) * 0.1;

                }
            }
        }

        if (evento.type == ALLEGRO_EVENT_TIMER)
            redesenhar = true;

        // DESENHO DAS TELAS
        if (redesenhar && al_is_event_queue_empty(fila)) {
            redesenhar = false;

            // MENU INICIAL
            if (estado == MENU) {
                al_clear_to_color(al_map_rgb(190, 150, 210));

                desenhar_tela_menu(fundoMenu, tituloMenu, fonteMenu,
                    botaoX, botaoLargura, botaoAltura);

                // CONTROLE DE VOLUME DO MENU
                al_draw_textf(
                    fonteMenu,
                    al_map_rgb(97, 53, 16),
                    640, 470,
                    ALLEGRO_ALIGN_CENTER,
                    "VOLUME: %.0f%%",
                    volumeMusica * 100
                );
            }

            // QUESTIONARIO
            else if (estado == QUESTIONARIO) {

                al_clear_to_color(al_map_rgb(30, 25, 50));

                al_draw_text(
                    tituloCinzel,
                    al_map_rgb(255, 220, 0),
                    640, 80,
                    ALLEGRO_ALIGN_CENTER,
                    faseAtual == 1
                    ? "Desafio do Egito Antigo"
                    : "Desafio da Grecia Antiga"
                );

                al_draw_textf(
                    fonteCinzel,
                    al_map_rgb(255, 255, 255),
                    640, 160,
                    ALLEGRO_ALIGN_CENTER,
                    "Pergunta %d de 4",
                    perguntaAtual + 1
                );

                al_draw_textf(
                    fonteCinzel,
                    al_map_rgb(255, 100, 100),
                    640, 195,
                    ALLEGRO_ALIGN_CENTER,
                    "Energia do chefe: %d/4",
                    4 - perguntaAtual
                );


                if (perguntaAtual < 4) {

                    char (*perguntasAtuais)[200];
                    char (*alternativasAtuais)[3][120];

                    if (faseAtual == 1) {
                        perguntasAtuais = perguntas;
                        alternativasAtuais = alternativas;
                    }
                    else {
                        perguntasAtuais = perguntasGrecia;
                        alternativasAtuais = alternativasGrecia;
                    }

                    al_draw_multiline_text(
                        fonteCinzel,
                        al_map_rgb(255, 255, 255),
                        640, 230,
                        900, 35,
                        ALLEGRO_ALIGN_CENTER,
                        perguntasAtuais[perguntaAtual]
                    );

                    for (int i = 0; i < 3; i++) {
                        al_draw_textf(
                            fonteCinzel,
                            al_map_rgb(255, 220, 150),
                            640, 360 + i * 65,
                            ALLEGRO_ALIGN_CENTER,
                            "%d - %s",
                            i + 1,
                            alternativasAtuais[perguntaAtual][i]
                        );
                    }
                }

                al_draw_text(
                    fonteCinzel,
                    al_map_rgb(255, 255, 255),
                    640, 590,
                    ALLEGRO_ALIGN_CENTER,
                    "Vidas restantes:"
                );

                for (int i = 0; i < vidas; i++) {
                    al_draw_filled_circle(
                        600 + i * 20, 630, 7,
                        al_map_rgb(220, 40, 40)
                    );
                }

                al_draw_text(
                    fonteCinzel,
                    al_map_rgb(200, 200, 200),
                    640, 675,
                    ALLEGRO_ALIGN_CENTER,
                    "Pressione 1, 2 ou 3 para responder"
                );
            }

            else if (estado == TRANSICAO_FASE) {

                al_clear_to_color(al_map_rgb(30, 25, 50));

                al_draw_text(
                    tituloCinzel,
                    al_map_rgb(255, 220, 0),
                    640, 180,
                    ALLEGRO_ALIGN_CENTER,
                    "FASE 1 CONCLUIDA!"
                );

                al_draw_text(
                    tituloCinzel,
                    al_map_rgb(255, 255, 255),
                    640, 250,
                    ALLEGRO_ALIGN_CENTER,
                    "BEM-VINDO A GRECIA ANTIGA!"
                );

                al_draw_text(
                    fonte,
                    al_map_rgb(220, 220, 220),
                    640, 330,
                    ALLEGRO_ALIGN_CENTER,
                    "Voce venceu Anubis e agora enfrentara o Minotauro."
                );

                al_draw_text(
                    fonte,
                    al_map_rgb(255, 220, 0),
                    640, 430,
                    ALLEGRO_ALIGN_CENTER,
                    "Pressione ENTER para continuar"
                );
            }

            // DEMAIS TELAS E GAMEPLAY
            else {


                    // DESENHA O FUNDO DA FASE ATUAL
                    if (faseAtual == 1) {
                        al_clear_to_color(al_map_rgb(240, 190, 120));
                    }
                    else {
                        al_clear_to_color(al_map_rgb(120, 190, 220));
                    }

                    if (fundoAtual != NULL) {
                        al_draw_bitmap(fundoAtual, -cameraX, 0, 0);
                    }

                int quantidadeEncontrada = 0;

                for (int i = 0; i < 3; i++) {
                    if (objetosEncontrados[i]) {
                        quantidadeEncontrada++;
                    }
                }

                // OBJETOS HISTÓRICOS ENCONTRADOS 
                al_draw_textf(
                    fonte,
                    al_map_rgb(255, 255, 255),
                    20, 50,
                    0,
                    "Objetos: %d/3",
                    quantidadeEncontrada
                );

                // FRAGMENTOS TEMPORAIS
                al_draw_textf(
                    fonte,
                    al_map_rgb(100, 220, 255),
                    20, 140,
                    0,
                    "Fragmentos Temporais: %d/%d",
                    fragmentosTemporais,
                    MAX_FRAGMENTOS_TEMPORAIS
                );

                //PONTUACAO
                al_draw_textf(
                    fonte,
                    al_map_rgb(255, 220, 0),
                    20, 80,
                    0,
                    "Pontuacao: %d",
                    pontuacao
                );
                //RECORDE
                al_draw_textf(
                    fonte,
                    al_map_rgb(255, 255, 255),
                    20, 110,
                    0,
                    "Recorde: %d",
                    recorde
                );

                // INDICADOR DA FASE ATUAL
                al_draw_text(
                    fonte,
                    al_map_rgb(255, 255, 255),
                    640, 30,
                    ALLEGRO_ALIGN_CENTER,
                    faseAtual == 1
                    ? "FASE 1 - EGITO ANTIGO"
                    : "FASE 2 - GRECIA ANTIGA"
                );

                // INDICADOR DE VIDAS
                al_draw_text(
                    fonte,
                    al_map_rgb(255, 255, 255),
                    1120, 30,
                    ALLEGRO_ALIGN_CENTER,
                    "Vidas:"
                );
                //VIDA
                for (int i = 0; i < 5; i++) {
                    ALLEGRO_COLOR corVida = (i < vidas)
                        ? al_map_rgb(220, 40, 40)
                        : al_map_rgb(120, 120, 120);

                    al_draw_filled_circle(
                        1070 + i * 25, 65, 8,
                        corVida
                    );
                }

                // INDICADOR DE FRAGMENTOS TEMPORAIS
                al_draw_text(
                    fonte,
                    al_map_rgb(255, 255, 255),
                    1120, 95,
                    ALLEGRO_ALIGN_CENTER,
                    "Fragmentos:"
                );

                //FRAGMENTOS TEMPORAIS
                for (int i = 0; i < MAX_FRAGMENTOS_TEMPORAIS; i++) {

                    ALLEGRO_COLOR corFragmento = (i < fragmentosTemporais)
                        ? al_map_rgb(0, 180, 255)       // Conquistado
                        : al_map_rgb(100, 100, 100);    // Nao conquistado

                    al_draw_filled_circle(
                        1100 + i * 40,
                        130,
                        10,
                        corFragmento
                    );
                }

                desenhar_plataformas(
                    plataformas,
                    qtdPlataformas,
                    cameraX,
                    faseAtual
                );

                desenhar_obstaculos(
                    obstaculos,
                    qtdObstaculos,
                    cameraX,
                    faseAtual
                );

                // DESENHA O CHEFE DA FASE ATUAL

                // DESENHA O CHEFE DA FASE ATUAL

                // DESENHA O ANUBIS
                if (faseAtual == 1 && spriteAnubisIdle != NULL) {

                    if (anubisAtacando && spriteAnubisAttack != NULL) {

                        al_draw_scaled_bitmap(
                            spriteAnubisAttack,
                            0, 0,
                            335, 512,
                            chefeX - cameraX - 59,
                            chefeY - 185,
                            141, 226,
                            0
                        );

                    }
                    else {

                        int origemX = quadroAnubisIdle * 215;

                        al_draw_scaled_bitmap(
                            spriteAnubisIdle,
                            origemX, 0,
                            215, 512,
                            chefeX - cameraX - 31,
                            chefeY - 185,
                            92, 226,
                            0
                        );
                    }
                }

                // DESENHA O MINOTAURO
                else if (faseAtual == 2 && spriteMinotauroIdle != NULL) {

                    if (minotauroAtacando && spriteMinotauroAttack != NULL) {

                        al_draw_scaled_bitmap(spriteMinotauroAttack,
                            0, 0, 260, 422,
                            chefeX - cameraX - 130, chefeY - 263,
                            179, 290, 0);

                    }
                    else {

                        int origemX = quadroMinotauroIdle * 185;

                        int larguraQuadro = 185;

                        if (quadroMinotauroIdle == 1) {
                            larguraQuadro = 186;
                        }

                        al_draw_scaled_bitmap(spriteMinotauroIdle,
                            origemX, 0, larguraQuadro, 422,
                            chefeX - cameraX - 103, chefeY - 263,
                            127, 290, 0);
                    }
                }

                // DESENHO PROVISORIO CASO A IMAGEM NAO SEJA CARREGADA
                else {

                    ALLEGRO_COLOR corChefe;

                    if (!chefeDesbloqueado) {
                        corChefe = al_map_rgb(80, 80, 80);
                    }
                    else {
                        corChefe = al_map_rgb(150, 60, 40);
                    }

                    al_draw_filled_rectangle(
                        chefeX - cameraX,
                        chefeY,
                        chefeX + larguraChefe - cameraX,
                        chefeY + alturaChefe,
                        corChefe
                    );

                    al_draw_rectangle(
                        chefeX - cameraX,
                        chefeY,
                        chefeX + larguraChefe - cameraX,
                        chefeY + alturaChefe,
                        al_map_rgb(255, 200, 0),
                        2
                    );
                }


                // DESENHA OS ATAQUES DO CHEFE
                for (int i = 0; i < MAX_ATAQUES_CHEFE; i++) {

                    if (ataquesChefe[i].ativo) {

                        // CENTRO DO PROJETIL
                        float centroX = ataquesChefe[i].x + 9 - cameraX;
                        float centroY = ataquesChefe[i].y + 9;

                        // PROJETIL DO ANUBIS - ENERGIA EGIPCIA
                        if (faseAtual == 1) {

                            // BRILHO EXTERNO DOURADO
                            al_draw_filled_circle(
                                centroX, centroY,
                                11,
                                al_map_rgb(120, 75, 150)
                            );

                            // CONTORNO DOURADO
                            al_draw_circle(
                                centroX, centroY,
                                10,
                                al_map_rgb(255, 190, 65),
                                2
                            );

                            // NUCLEO ROXO
                            al_draw_filled_circle(
                                centroX, centroY,
                                6,
                                al_map_rgb(155, 65, 220)
                            );

                            // CENTRO LUMINOSO
                            al_draw_filled_circle(
                                centroX - 2, centroY - 2,
                                2,
                                al_map_rgb(240, 200, 255)
                            );
                        }

                        // PROJETIL DO MINOTAURO - ENERGIA GREGA
                        else if (faseAtual == 2) {

                            // BRILHO EXTERNO AZUL
                            al_draw_filled_circle(
                                centroX, centroY,
                                11,
                                al_map_rgb(40, 90, 150)
                            );

                            // CONTORNO AZUL-CLARO
                            al_draw_circle(
                                centroX, centroY,
                                10,
                                al_map_rgb(100, 210, 255),
                                2
                            );

                            // NUCLEO VIOLETA
                            al_draw_filled_circle(
                                centroX, centroY,
                                6,
                                al_map_rgb(115, 85, 230)
                            );

                            // CENTRO LUMINOSO
                            al_draw_filled_circle(
                                centroX - 2, centroY - 2,
                                2,
                                al_map_rgb(210, 225, 255)
                            );
                        }
                    }
                }


                desenhar_personagem(
                    posicaoX, posicaoY,
                    larguraPersonagem, alturaPersonagem,
                    cameraX, personagemVisivel,
                    spriteIdle, quadroIdle,
                    spriteWalk, quadroWalk,
                    spriteJump, quadroJump,
                    personagemAndando, personagemPulando,
                    olhandoEsquerda
                );

                for (int i = 0; i < 3; i++) {

                    ALLEGRO_BITMAP* imagemObjeto = NULL;

                    // Seleciona a imagem correspondente ao objeto
                    if (faseAtual == 1) {
                        if (i == 0) {
                            imagemObjeto = imagemPapiro;
                        }
                        else if (i == 1) {
                            imagemObjeto = imagemVasoCanopico;
                        }
                        else if (i == 2) {
                            imagemObjeto = imagemShaduf;
                        }
                    }
                    else if (faseAtual == 2) {
                        if (i == 0) imagemObjeto = imagemAnfora;
                        else if (i == 1) imagemObjeto = imagemEscudo;
                        else if (i == 2) imagemObjeto = imagemPergaminho;
                    }

                    desenhar_objeto_interativo(
                        objetosHistoricos[i],
                        cameraX,
                        pertoDoObjeto && objetoAtual == i,
                        objetosEncontrados[i],
                        fonte,
                        faseAtual,
                        imagemObjeto
                    );
                }

                // AVISO PARA FALAR COM ANUBIS
                if (pertoDoChefe && !mostrarInformacao && !mostrarDialogoChefe) {
                    al_draw_text(
                        fonte,
                        al_map_rgb(255, 255, 255),
                        chefeX - cameraX,
                        chefeY - 25,
                        0,
                        faseAtual == 1
                        ? "E - Falar com Anubis"
                        : "E - Falar com Minotauro"
                    );
                }

                // DIALOGO INICIAL DO ANUBIS
                if (mostrarDialogoChefe) {

                    // Fundo da caixa
                    al_draw_filled_rounded_rectangle(
                        300, 200, 980, 520,
                        20, 20,
                        al_map_rgba(0, 0, 0, 230)
                    );

                    // Borda dourada
                    al_draw_rounded_rectangle(
                        300, 200, 980, 520,
                        20, 20,
                        al_map_rgb(255, 200, 0),
                        3
                    );

                    // Titulo
                    al_draw_text(
                        fonte,
                        al_map_rgb(255, 200, 0),
                        640, 240,
                        ALLEGRO_ALIGN_CENTER,
                        faseAtual == 1
                        ? "ANUBIS - GUARDIAO DO SUBMUNDO"
                        : "MINOTAURO - GUARDIAO DO LABIRINTO"
                    );

                    // Mensagem
                    al_draw_multiline_text(
                        fonte,
                        al_map_rgb(255, 255, 255),
                        340, 300,
                        600, 28,
                        ALLEGRO_ALIGN_LEFT,
                        faseAtual == 1
                        ? "Voce encontrou os tres artefatos do Egito Antigo. Agora precisa provar seus conhecimentos para enfrentar Anubis!"
                        : "Voce encontrou os tres artefatos da Grecia Antiga. Agora precisa provar seus conhecimentos para enfrentar o Minotauro!"
                    );

                    // Instrucao
                    al_draw_text(
                        fonte,
                        al_map_rgb(255, 220, 0),
                        640, 470,
                        ALLEGRO_ALIGN_CENTER,
                        "Aperte E para iniciar a batalha"
                    );
                }

                if (mostrarInformacao && objetoAtual != -1) {
                    desenhar_caixa_informacao(
                        objetosHistoricos[objetoAtual],
                        fonte,
                        mostrarInformacao,
                        faseAtual
                    );
                }

                if (estado == PAUSA) {
                    desenhar_tela_pausa(tituloCinzel, fonteCinzel, botaoX, botaoLargura, botaoAltura);

                    // CONTROLE DE VOLUME DA PAUSA
                    al_draw_textf(
                        fonteCinzel,
                        al_map_rgb(255, 255, 255),
                        640, 485,
                        ALLEGRO_ALIGN_CENTER,
                        "Volume: %.0f%%",
                        volumeMusica * 100
                    );
                }

                else if (estado == DERROTA) {
                    desenhar_tela_derrota(tituloCinzel, fonteCinzel, botaoX, botaoLargura, botaoAltura);
                }
                else if (estado == VITORIA) {
                    desenhar_tela_vitoria(
                        tituloCinzel, fonteCinzel,
                        botaoX, botaoLargura, botaoAltura,
                        pontuacao, fragmentosTemporais, vidas
                    );
                }
                else if (estado == JORNADA_INCOMPLETA) {
                    desenhar_tela_jornada_incompleta(
                        tituloCinzel, fonteCinzel,
                        botaoX, botaoLargura, botaoAltura,
                        pontuacao, fragmentosTemporais, vidas
                    );
                }
            }
            // Escolhe a música de acordo com a tela e a fase
            int musicaDesejada = -1;

            if (estado == MENU) {
                musicaDesejada = 0;
            }
            else if (faseAtual == 1) {
                musicaDesejada = 1;
            }
            else if (faseAtual == 2) {
                musicaDesejada = 2;
            }

            // Troca a música somente quando necessário
            if (musicaDesejada != musicaAtual) {

                // Para e libera a música anterior
                if (musicaMenu != NULL) {
                    al_set_audio_stream_playing(musicaMenu, false);
                    al_detach_audio_stream(musicaMenu);
                    al_destroy_audio_stream(musicaMenu);
                    musicaMenu = NULL;
                }

                if (musicaEgito != NULL) {
                    al_set_audio_stream_playing(musicaEgito, false);
                    al_detach_audio_stream(musicaEgito);
                    al_destroy_audio_stream(musicaEgito);
                    musicaEgito = NULL;
                }

                if (musicaGrecia != NULL) {
                    al_set_audio_stream_playing(musicaGrecia, false);
                    al_detach_audio_stream(musicaGrecia);
                    al_destroy_audio_stream(musicaGrecia);
                    musicaGrecia = NULL;
                }

                // Carrega a música escolhida
                if (musicaDesejada == 0) {
                    musicaMenu = al_load_audio_stream("assets/sons/musica_menu.mp3", 4, 2048);

                    if (musicaMenu != NULL) {
                        al_set_audio_stream_playmode(musicaMenu, ALLEGRO_PLAYMODE_LOOP);
                        al_attach_audio_stream_to_mixer(musicaMenu, al_get_default_mixer());
                        al_set_audio_stream_gain(musicaMenu, volumeMusica);
                        al_set_audio_stream_playing(musicaMenu, true);
                    }
                }
                else if (musicaDesejada == 1) {
                    musicaEgito = al_load_audio_stream("assets/sons/musica_egito.mp3", 4, 2048);

                    if (musicaEgito != NULL) {
                        al_set_audio_stream_playmode(musicaEgito, ALLEGRO_PLAYMODE_LOOP);
                        al_attach_audio_stream_to_mixer(musicaEgito, al_get_default_mixer());
                        al_set_audio_stream_gain(musicaEgito, volumeMusica);
                        al_set_audio_stream_playing(musicaEgito, true);
                    }
                }
                else if (musicaDesejada == 2) {
                    musicaGrecia = al_load_audio_stream("assets/sons/musica_grecia.mp3", 4, 2048);

                    if (musicaGrecia != NULL) {
                        al_set_audio_stream_playmode(musicaGrecia, ALLEGRO_PLAYMODE_LOOP);
                        al_attach_audio_stream_to_mixer(musicaGrecia, al_get_default_mixer());
                        al_set_audio_stream_gain(musicaGrecia, volumeMusica);
                        al_set_audio_stream_playing(musicaGrecia, true);
                    }
                }

                musicaAtual = musicaDesejada;
            }

            // Atualiza o volume da música atual
            if (musicaMenu != NULL) {
                al_set_audio_stream_gain(musicaMenu, volumeMusica);
            }

            if (musicaEgito != NULL) {
                al_set_audio_stream_gain(musicaEgito, volumeMusica);
            }

            if (musicaGrecia != NULL) {
                al_set_audio_stream_gain(musicaGrecia, volumeMusica);
            }


            al_flip_display();
        }
    }

    // FINALIZACAO E LIBERACAO DE RECURSOS
    al_destroy_timer(timer);
    al_destroy_event_queue(fila);

    // LIBERA OS EFEITOS SONOROS
    if (somPulo != NULL) {
        al_destroy_sample(somPulo);
    }

    if (somDano != NULL) {
        al_destroy_sample(somDano);
    }

    if (somDisparo != NULL) {
        al_destroy_sample(somDisparo);
    }
    
    // LIBERA AS MUSICAS
    if (musicaMenu != NULL) {
        al_set_audio_stream_playing(musicaMenu, false);
        al_detach_audio_stream(musicaMenu);
        al_destroy_audio_stream(musicaMenu);
    }

    if (musicaEgito != NULL) {
        al_set_audio_stream_playing(musicaEgito, false);
        al_detach_audio_stream(musicaEgito);
        al_destroy_audio_stream(musicaEgito);
    }

    if (musicaGrecia != NULL) {
        al_set_audio_stream_playing(musicaGrecia, false);
        al_detach_audio_stream(musicaGrecia);
        al_destroy_audio_stream(musicaGrecia);
    }

    // FINALIZA O SISTEMA DE AUDIO
    al_uninstall_audio();
   
    // LIBERA AS IMAGENS DOS OBJETOS DO EGITO
    if (imagemPapiro != NULL) {
        al_destroy_bitmap(imagemPapiro);
    }

    if (imagemVasoCanopico != NULL) {
        al_destroy_bitmap(imagemVasoCanopico);
    }

    if (imagemShaduf != NULL) {
        al_destroy_bitmap(imagemShaduf);
    }

    // LIBERA AS IMAGENS DOS OBJETOS DA GRECIA
    if (imagemAnfora != NULL) {
        al_destroy_bitmap(imagemAnfora);
    }

    if (imagemEscudo != NULL) {
        al_destroy_bitmap(imagemEscudo);
    }

    if (imagemPergaminho != NULL) {
        al_destroy_bitmap(imagemPergaminho);
    }

    if (spriteIdle != NULL) {
        al_destroy_bitmap(spriteIdle);
    }

    if (spriteWalk != NULL) {
        al_destroy_bitmap(spriteWalk);
    }

    if (spriteJump != NULL) {
        al_destroy_bitmap(spriteJump);
    }

    // LIBERA OS SPRITES DO ANUBIS
    if (spriteAnubisIdle != NULL) {
        al_destroy_bitmap(spriteAnubisIdle);
    }

    if (spriteAnubisAttack != NULL) {
        al_destroy_bitmap(spriteAnubisAttack);
    }

    // LIBERA OS SPRITES DO MINOTAURO
    if (spriteMinotauroIdle != NULL) {
        al_destroy_bitmap(spriteMinotauroIdle);
    }

    if (spriteMinotauroAttack != NULL) {
        al_destroy_bitmap(spriteMinotauroAttack);
    }

    if (fundoAtual != NULL) {
        al_destroy_bitmap(fundoAtual);
    }

    if (fundoMenu != NULL) {
        al_destroy_bitmap(fundoMenu);
    }

    al_destroy_display(display);

    // LIBERA AS FONTES DO MENU
    if (tituloMenu != titulo && tituloMenu != fonte) {
        al_destroy_font(tituloMenu);
    }

    if (fonteMenu != fonte && fonteMenu != titulo &&
        fonteMenu != tituloMenu) {
        al_destroy_font(fonteMenu);
    }

    // LIBERA AS FONTES ORIGINAIS
    if (titulo != fonte) {
        al_destroy_font(titulo);
    }

    // LIBERA AS FONTES DO QUESTIONARIO
    if (tituloCinzel != titulo &&
        tituloCinzel != fonte &&
        tituloCinzel != tituloMenu &&
        tituloCinzel != fonteMenu) {
        al_destroy_font(tituloCinzel);
    }

    if (fonteCinzel != fonte &&
        fonteCinzel != titulo &&
        fonteCinzel != tituloMenu &&
        fonteCinzel != fonteMenu &&
        fonteCinzel != tituloCinzel) {
        al_destroy_font(fonteCinzel);
    }

    al_destroy_font(fonte);

    return 0;
}