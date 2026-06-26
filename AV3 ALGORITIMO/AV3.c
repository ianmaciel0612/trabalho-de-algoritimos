/*
    Trabalho da faculdade - Sistema de Gerenciamento Academico
    Disciplina de Estrutura de Dados / Programação em C

    Esse programa serve para cadastrar Aluno, Curso, Turma e Matricula.
    Da pra cadastrar, consultar, alterar, excluir, ordenar e imprimir.

    Usei vetor de struct pra guardar os dados (igual a professora mostrou
    em sala), nao usei lista encadeada porque ainda nao aprendi bem.
*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <locale.h>
#include <unistd.h>
#include <ctype.h>

#define max 50 /* tamanho maximo dos vetores, ou seja, quantos registros cabem */

/* variaveis globais - sei que nao é o ideal usar tanta variavel global,
   mas ficou mais facil de usar em todas as funcoes sem ter que passar
   tudo por parametro */
int op = 0, sop = 0, ida = 0, idc = 0, idt = 0, idm = 0, cont;
char resp, nome1[30], nome2[30], cpf[15];
_Bool enc = false, enc_fk = false; /* enc = encontrou, enc_fk = encontrou a chave estrangeira */

/* aqui ficam as 4 struct que o sistema usa */

struct aluno {
    char pk_cpf[15];        /* chave primaria do aluno (pk = chave primaria) */
    char nome[max];
    char admissao[11];      /* data que o aluno entrou, formato DD/MM/AAAA */
    char dtNasc[11];        /* data de nascimento */
    char escolaridade[max];
};

struct curso {
    int pk_codCurso;
    char nome[max];
    int cargaHoraria;
    char modalidade[20];    /* Presencial, Semi-Presencial ou Online */
};

struct turma {
    int pk_codTurma;
    char nomeTurma[max];
    int qtdAlunos;
    char turno[20];
};

struct matricula {
    int pk_ra;          /* RA = registro do aluno, e a chave primaria da matricula */
    char fk_cpf[15];        /* fk = chave estrangeira (vem do CPF do aluno) */
    int fk_codTurma;
    int fk_codCurso;
};

/* variavel "auxiliar" de cada struct, uso ela pra montar o registro
   antes de jogar dentro do vetor (tabela) */
struct aluno a;
struct curso c;
struct turma t;
struct matricula m;

/* os vetores que funcionam como as "tabelas" do sistema */
struct aluno tbaluno[max];
struct curso tbcurso[max];
struct turma tbturma[max];
struct matricula tbmatricula[max];


/* essa funcao serve so pra limpar o que ficou sobrando no teclado
   depois que a gente usa scanf, porque o scanf de int/float deixa
   o '\n' lá e da problema quando a gente usa fgets depois.
   Isso me deu muita dor de cabeca ate eu entender hahaha */
void limparBuffer() {
    int ch;
    while ((ch = fgetc(stdin)) != '\n' && ch != EOF);
}

/* desenha o submenu na tela, recebe o titulo pra mostrar qual operacao
   a gente ta fazendo (cadastrar, alterar, etc) */
void subMenu(const char *titulo) {
    printf("***********************************\n");
    printf("* SUBMENU - %-21s *\n", titulo);
    printf("***********************************\n");
    printf("* 1 - ALUNO                       *\n");
    printf("* 2 - CURSO                       *\n");
    printf("* 3 - TURMA                       *\n");
    printf("* 4 - MATRICULA                   *\n");
    printf("* 5 - RETORNAR                    *\n");
    printf("***********************************\n\n");
}

/* menu principal do sistema */
void menu() {
    printf("***********************************\n");
    printf("* MENU PRINCIPAL                  *\n");
    printf("***********************************\n");
    printf("* 1 - CADASTRAR                   *\n");
    printf("* 2 - CONSULTAR                   *\n");
    printf("* 3 - ALTERAR                     *\n");
    printf("* 4 - EXCLUIR                     *\n");
    printf("* 5 - ORDENAR                     *\n");
    printf("* 6 - IMPRIMIR                    *\n");
    printf("* 7 - FINALIZAR                   *\n");
    printf("***********************************\n\n");
}

/* menu da parte de ordenar (crescente ou decrescente) */
void submenuOrdenar() {
    printf("***********************************\n");
    printf("* ORDENAR                         *\n");
    printf("***********************************\n");
    printf("* 1 - CRESCENTE                   *\n");
    printf("* 2 - DECRESCENTE                 *\n");
    printf("* 3 - RETORNAR                    *\n");
    printf("***********************************\n\n");
}

/* essa funcao monta o texto certo dependendo de qual entidade o usuario
   escolheu pra ordenar (1-aluno, 2-curso, 3-turma, 4-matricula).
   Uso as variaveis globais nome1 e nome2 pra guardar o nome do campo
   que vai aparecer no menu */
void submenuOpcaoOrdenar(int opcao) {
    switch(opcao) {
        case 1:
            strcpy(nome1, "CPF");
            strcpy(nome2, "Nome");
            break;
        case 2:
            strcpy(nome1, "Codigo do Curso");
            strcpy(nome2, "Nome do curso");
            break;
        case 3:
            strcpy(nome1, "Codigo da Turma");
            strcpy(nome2, "Nome da Turma");
            break;
        case 4:
            strcpy(nome1, "Registro do aluno (RA)");
            strcpy(nome2, "CPF do aluno");
            break;
        default:
            /* se a pessoa digitar um numero fora de 1 a 4 */
            if ((opcao < 1) || (opcao > 4)) {
                system("clear");
                printf("Opção inválida!\n");
                sleep(3);
            }
            break;
    }
    if ((opcao > 0) && (opcao < 5)) {
        printf("***********************************\n");
        printf("             ORDENAR               \n");
        printf("***********************************\n");
        printf("   1 - %s\n", nome1);
        printf("   2 - %s\n", nome2);
        printf("   3 - RETORNAR\n");
        printf("***********************************\n\n");
    }
}

/* ===================================================================
   FUNCOES DE BUSCA

   Aqui embaixo tem uma funcao de busca pra cada tabela. Todas elas
   fazem a mesma coisa: percorrem o vetor procurando pela chave
   primaria e devolvem a POSICAO (indice) onde acharam, ou -1 se
   nao achou nada. Isso ajuda muito porque depois eu uso esse indice
   pra alterar, excluir ou mostrar os dados certos.
   =================================================================== */

int buscar_aluno_index(char cpf_busca[15]) {
    int i;
    for (i = 0; i < ida; i++) {
        if (strcmp(tbaluno[i].pk_cpf, cpf_busca) == 0) {
            return i; /* achou, devolve a posicao */
        }
    }
    return -1; /* nao achou */
}

int buscar_curso_index(int codCurso) {
    int i;
    for (i = 0; i < idc; i++) {
        if (tbcurso[i].pk_codCurso == codCurso) {
            return i;
        }
    }
    return -1;
}

int buscar_turma_index(int codTurma) {
    int i;
    for (i = 0; i < idt; i++) {
        if (tbturma[i].pk_codTurma == codTurma) {
            return i;
        }
    }
    return -1;
}

int buscar_matricula_index(int ra) {
    int i;
    for (i = 0; i < idm; i++) {
        if (tbmatricula[i].pk_ra == ra) {
            return i;
        }
    }
    return -1;
}

/* essas funcoes aqui sao tipo um "atalho": elas chamam as funcoes de
   busca por indice de cima e so devolvem true ou false (achou ou nao
   achou). Uso elas em varios lugares onde eu so preciso saber se
   existe ou nao, sem precisar guardar a posicao */
_Bool buscar_aluno_pk_cpf(char cpf_busca[15]) {
    if (buscar_aluno_index(cpf_busca) != -1) return true;
    return false;
}
_Bool buscar_curso_pk_codCurso(int codCurso) {
    if (buscar_curso_index(codCurso) != -1) return true;
    return false;
}
_Bool buscar_turma_pk_codTurma(int codTurma) {
    if (buscar_turma_index(codTurma) != -1) return true;
    return false;
}
_Bool buscar_matricula_pk_ra(int ra) {
    if (buscar_matricula_index(ra) != -1) return true;
    return false;
}

/* ===================================================================
   VALIDACOES

   O professor pediu pra validar CPF, data e campo vazio, entao fiz
   umas funcoes simples que checam isso "na mao", olhando caractere
   por caractere. Nao é o jeito mais avançado de fazer, mas é o jeito
   que eu consegui pensar usando isdigit().
   =================================================================== */

/* confere se o CPF ta no formato 000.000.000-00
   a ideia é: tem que ter 14 caracteres, e nas posicoes 3 e 7 tem
   que ter um ponto, na posicao 11 tem que ter um hifen, e todo
   resto tem que ser numero */
_Bool validar_formato_cpf(char cpf_validar[15]) {
    int i;
    char ch;

    if (strlen(cpf_validar) != 14) {
        return false;
    }

    for (i = 0; i < 14; i++) {
        ch = cpf_validar[i];
        if (i == 3 || i == 7) {
            if (ch != '.') return false;
        } else if (i == 11) {
            if (ch != '-') return false;
        } else {
            if (isdigit((unsigned char)ch) == 0) return false;
        }
    }
    return true;
}

/* confere se a data ta no formato DD/MM/AAAA, e tambem confere se
   o mes ta entre 1 e 12 e o dia entre 1 e 31 (nao confere se o mes
   tem 30 ou 31 dias, isso ainda ta meio avançado pra mim rs, da pra
   melhorar depois) */
_Bool validar_data(char data[11]) {
    int i;
    char ch;
    int dia, mes, ano;

    if (strlen(data) != 10) {
        return false;
    }

    for (i = 0; i < 10; i++) {
        ch = data[i];
        if (i == 2 || i == 5) {
            if (ch != '/') return false;
        } else {
            if (isdigit((unsigned char)ch) == 0) return false;
        }
    }

    /* atoi transforma o texto em numero, ai eu uso isso pra checar
       se o dia e o mes fazem sentido */
    dia = atoi(data);
    mes = atoi(data + 3);
    ano = atoi(data + 6);

    if (mes < 1 || mes > 12) return false;
    if (dia < 1 || dia > 31) return false;
    if (ano < 1900 || ano > 2100) return false;

    return true;
}

/* essa funcao verifica se o texto ta vazio (ou só com espaço em
   branco, porque se a pessoa só apertar espaço e enter conta como
   "vazio" tambem) */
_Bool campo_preenchido(char *texto) {
    int i = 0;
    while (texto[i] != '\0') {
        if (isspace((unsigned char)texto[i]) == 0) {
            return true; /* achou um caractere que nao é espaço, entao tem conteudo */
        }
        i++;
    }
    return false; /* só tinha espaço ou tava vazio mesmo */
}

/* ===================================================================
   VERIFICACAO DE DEPENDENCIA (pra nao deixar excluir errado)

   O professor pediu pra nao deixar excluir aluno/curso/turma se
   tiver matricula usando ele. Entao essas 3 funcoes aqui percorrem
   a tabela de matricula procurando se alguma matricula usa aquele
   CPF / codigo do curso / codigo da turma.
   =================================================================== */
_Bool matricula_vinculada_aluno(char cpf_busca[15]) {
    int i;
    for (i = 0; i < idm; i++) {
        if (strcmp(tbmatricula[i].fk_cpf, cpf_busca) == 0) {
            return true;
        }
    }
    return false;
}

_Bool matricula_vinculada_curso(int codCurso) {
    int i;
    for (i = 0; i < idm; i++) {
        if (tbmatricula[i].fk_codCurso == codCurso) {
            return true;
        }
    }
    return false;
}

_Bool matricula_vinculada_turma(int codTurma) {
    int i;
    for (i = 0; i < idm; i++) {
        if (tbmatricula[i].fk_codTurma == codTurma) {
            return true;
        }
    }
    return false;
}

/* ===================================================================
   ORDENACAO

   Essa funcao ordena o vetor que a pessoa escolher, usando o
   metodo de ordenacao por troca (bolha/bubble sort, foi o que a
   gente aprendeu na materia). O "ident" diz se é crescente(1) ou
   decrescente(2), "entidade" diz qual vetor (1-aluno,2-curso,
   3-turma,4-matricula) e "subop" diz qual campo vai usar pra
   comparar.

   Confesso que esse switch dentro de switch dentro de for ficou
   bem grandao, mas foi o jeito que eu consegui fazer funcionar
   pra todas as combinacoes.
   =================================================================== */
void ordenar(int ident, int entidade, int subop) {
    int id = 0;
    int i, y;

    /* descobre quantos registros tem na tabela escolhida */
    switch(entidade) {
        case 1: id = ida; break;
        case 2: id = idc; break;
        case 3: id = idt; break;
        case 4: id = idm; break;
    }

    if (ident == 1) {
        /* ORDEM CRESCENTE */
        for(i = 0; i < id - 1; i++) {
            for(y = i + 1; y < id; y++) {

                if (entidade == 1) {
                    if (subop == 1) {
                        if (strcmp(tbaluno[i].pk_cpf, tbaluno[y].pk_cpf) > 0) {
                            a = tbaluno[i];
                            tbaluno[i] = tbaluno[y];
                            tbaluno[y] = a;
                        }
                    } else if (subop == 2) {
                        if (strcmp(tbaluno[i].nome, tbaluno[y].nome) > 0) {
                            a = tbaluno[i];
                            tbaluno[i] = tbaluno[y];
                            tbaluno[y] = a;
                        }
                    }

                } else if (entidade == 2) {
                    if (subop == 1) {
                        if (tbcurso[i].pk_codCurso > tbcurso[y].pk_codCurso) {
                            c = tbcurso[i];
                            tbcurso[i] = tbcurso[y];
                            tbcurso[y] = c;
                        }
                    } else if (subop == 2) {
                        if (strcmp(tbcurso[i].nome, tbcurso[y].nome) > 0) {
                            c = tbcurso[i];
                            tbcurso[i] = tbcurso[y];
                            tbcurso[y] = c;
                        }
                    }

                } else if (entidade == 3) {
                    if (subop == 1) {
                        if (tbturma[i].pk_codTurma > tbturma[y].pk_codTurma) {
                            t = tbturma[i];
                            tbturma[i] = tbturma[y];
                            tbturma[y] = t;
                        }
                    } else if (subop == 2) {
                        if (strcmp(tbturma[i].nomeTurma, tbturma[y].nomeTurma) > 0) {
                            t = tbturma[i];
                            tbturma[i] = tbturma[y];
                            tbturma[y] = t;
                        }
                    }

                } else if (entidade == 4) {
                    if (subop == 1) {
                        if (tbmatricula[i].pk_ra > tbmatricula[y].pk_ra) {
                            m = tbmatricula[i];
                            tbmatricula[i] = tbmatricula[y];
                            tbmatricula[y] = m;
                        }
                    } else if (subop == 2) {
                        if (strcmp(tbmatricula[i].fk_cpf, tbmatricula[y].fk_cpf) > 0) {
                            m = tbmatricula[i];
                            tbmatricula[i] = tbmatricula[y];
                            tbmatricula[y] = m;
                        }
                    }
                }

            }
        }

    } else if (ident == 2) {
        /* ORDEM DECRESCENTE - é a mesma logica de cima, só que com
           o sinal de comparacao trocado ( < em vez de > ) */
        for(i = 0; i < id - 1; i++) {
            for(y = i + 1; y < id; y++) {

                if (entidade == 1) {
                    if (subop == 1) {
                        if (strcmp(tbaluno[i].pk_cpf, tbaluno[y].pk_cpf) < 0) {
                            a = tbaluno[i];
                            tbaluno[i] = tbaluno[y];
                            tbaluno[y] = a;
                        }
                    } else if (subop == 2) {
                        if (strcmp(tbaluno[i].nome, tbaluno[y].nome) < 0) {
                            a = tbaluno[i];
                            tbaluno[i] = tbaluno[y];
                            tbaluno[y] = a;
                        }
                    }

                } else if (entidade == 2) {
                    if (subop == 1) {
                        if (tbcurso[i].pk_codCurso < tbcurso[y].pk_codCurso) {
                            c = tbcurso[i];
                            tbcurso[i] = tbcurso[y];
                            tbcurso[y] = c;
                        }
                    } else if (subop == 2) {
                        if (strcmp(tbcurso[i].nome, tbcurso[y].nome) < 0) {
                            c = tbcurso[i];
                            tbcurso[i] = tbcurso[y];
                            tbcurso[y] = c;
                        }
                    }

                } else if (entidade == 3) {
                    if (subop == 1) {
                        if (tbturma[i].pk_codTurma < tbturma[y].pk_codTurma) {
                            t = tbturma[i];
                            tbturma[i] = tbturma[y];
                            tbturma[y] = t;
                        }
                    } else if (subop == 2) {
                        if (strcmp(tbturma[i].nomeTurma, tbturma[y].nomeTurma) < 0) {
                            t = tbturma[i];
                            tbturma[i] = tbturma[y];
                            tbturma[y] = t;
                        }
                    }

                } else if (entidade == 4) {
                    if (subop == 1) {
                        if (tbmatricula[i].pk_ra < tbmatricula[y].pk_ra) {
                            m = tbmatricula[i];
                            tbmatricula[i] = tbmatricula[y];
                            tbmatricula[y] = m;
                        }
                    } else if (subop == 2) {
                        if (strcmp(tbmatricula[i].fk_cpf, tbmatricula[y].fk_cpf) < 0) {
                            m = tbmatricula[i];
                            tbmatricula[i] = tbmatricula[y];
                            tbmatricula[y] = m;
                        }
                    }
                }

            }
        }
    }
}

/* ===================================================================
   IMPRESSAO / RELATORIOS

   Essa funcao mostra os dados na tela. O parametro "entidade" diz
   o que vai imprimir: 1-aluno, 2-curso, 3-turma, 4-matricula e
   5-relatorio geral (que mostra tudo junto, foi um pedido extra
   que o professor passou).
   =================================================================== */
void imprimir(int entidade) {
    int i;

    system("clear");

    switch(entidade) {

        case 1: /* relatorio de alunos */
            if (ida > 0) {
                printf("===== RELATORIO DE ALUNOS (%d cadastrados) =====\n\n", ida);
                for (i = 0; i < ida; i++) {
                    printf("CPF: %s \n", tbaluno[i].pk_cpf);
                    printf("Nome: %s \n", tbaluno[i].nome);
                    printf("Admissão: %s \n", tbaluno[i].admissao);
                    printf("Data de Nascimento: %s \n", tbaluno[i].dtNasc);
                    printf("Escolaridade: %s \n\n", tbaluno[i].escolaridade);
                }
            } else {
                printf("Nenhum aluno cadastrado!\n");
            }
            break;

        case 2: /* relatorio de cursos */
            if (idc > 0) {
                printf("===== RELATORIO DE CURSOS (%d cadastrados) =====\n\n", idc);
                for (i = 0; i < idc; i++) {
                    printf("Código do Curso: %d \n", tbcurso[i].pk_codCurso);
                    printf("Nome: %s \n", tbcurso[i].nome);
                    printf("Carga Horária: %d horas\n", tbcurso[i].cargaHoraria);
                    printf("Modalidade: %s \n\n", tbcurso[i].modalidade);
                }
            } else {
                printf("Nenhum curso cadastrado!\n");
            }
            break;

        case 3: /* relatorio de turmas */
            if (idt > 0) {
                printf("===== RELATORIO DE TURMAS (%d cadastradas) =====\n\n", idt);
                for (i = 0; i < idt; i++) {
                    printf("Código da Turma: %d \n", tbturma[i].pk_codTurma);
                    printf("Nome da Turma: %s \n", tbturma[i].nomeTurma);
                    printf("Quantidade de Alunos: %d \n", tbturma[i].qtdAlunos);
                    printf("Turno: %s \n\n", tbturma[i].turno);
                }
            } else {
                printf("Nenhuma turma cadastrada!\n");
            }
            break;

        case 4: /* relatorio de matriculas */
            if (idm > 0) {
                printf("===== RELATORIO DE MATRICULAS (%d cadastradas) =====\n\n", idm);
                for (i = 0; i < idm; i++) {
                    printf("Registro do Aluno (RA): %d \n", tbmatricula[i].pk_ra);
                    printf("CPF do Aluno: %s \n", tbmatricula[i].fk_cpf);
                    printf("Código da Turma: %d \n", tbmatricula[i].fk_codTurma);
                    printf("Código do Curso: %d \n\n", tbmatricula[i].fk_codCurso);
                }
            } else {
                printf("Nenhuma matrícula cadastrada!\n");
            }
            break;

        case 5: /* relatorio geral - mostra TUDO que tem no sistema */
            printf("=========================================\n");
            printf("        RELATORIO GERAL DO SISTEMA      \n");
            printf("=========================================\n\n");

            printf("----------- ALUNOS (%d) -----------\n\n", ida);
            if (ida > 0) {
                for (i = 0; i < ida; i++) {
                    printf("CPF: %s | Nome: %s | Admissão: %s | Nasc.: %s | Escolaridade: %s\n",
                           tbaluno[i].pk_cpf, tbaluno[i].nome, tbaluno[i].admissao,
                           tbaluno[i].dtNasc, tbaluno[i].escolaridade);
                }
            } else {
                printf("Nenhum aluno cadastrado.\n");
            }

            printf("\n----------- CURSOS (%d) -----------\n\n", idc);
            if (idc > 0) {
                for (i = 0; i < idc; i++) {
                    printf("Código: %d | Nome: %s | Carga Horária: %dh | Modalidade: %s\n",
                           tbcurso[i].pk_codCurso, tbcurso[i].nome,
                           tbcurso[i].cargaHoraria, tbcurso[i].modalidade);
                }
            } else {
                printf("Nenhum curso cadastrado.\n");
            }

            printf("\n----------- TURMAS (%d) -----------\n\n", idt);
            if (idt > 0) {
                for (i = 0; i < idt; i++) {
                    printf("Código: %d | Nome: %s | Qtd. Alunos: %d | Turno: %s\n",
                           tbturma[i].pk_codTurma, tbturma[i].nomeTurma,
                           tbturma[i].qtdAlunos, tbturma[i].turno);
                }
            } else {
                printf("Nenhuma turma cadastrada.\n");
            }

            printf("\n----------- MATRICULAS (%d) -----------\n\n", idm);
            if (idm > 0) {
                for (i = 0; i < idm; i++) {
                    /* pra mostrar o nome certo na matricula, eu busco
                       o indice do aluno, do curso e da turma usando as
                       chaves estrangeiras (fk) que ficam guardadas
                       dentro da struct matricula */
                    int ia = buscar_aluno_index(tbmatricula[i].fk_cpf);
                    int ic = buscar_curso_index(tbmatricula[i].fk_codCurso);
                    int it = buscar_turma_index(tbmatricula[i].fk_codTurma);

                    printf("RA: %d | Aluno: ", tbmatricula[i].pk_ra);
                    if (ia != -1) printf("%s", tbaluno[ia].nome); else printf("(desconhecido)");

                    printf(" | Curso: ");
                    if (ic != -1) printf("%s", tbcurso[ic].nome); else printf("(desconhecido)");

                    printf(" | Turma: ");
                    if (it != -1) printf("%s", tbturma[it].nomeTurma); else printf("(desconhecida)");

                    printf("\n");
                }
            } else {
                printf("Nenhuma matrícula cadastrada.\n");
            }

            printf("\n=========================================\n");
            break;
    }
}

/* ===================================================================
   CONSULTA CRUZADA DA MATRICULA (item bonus que o professor pediu)

   Quando a pessoa consulta uma matricula pelo RA, em vez de só
   mostrar os codigos das chaves estrangeiras (fk_cpf, fk_codCurso,
   fk_codTurma), essa funcao busca o registro completo do aluno, do
   curso e da turma e mostra o nome de cada um. Acho que isso ai
   chama "join" no banco de dados, mas aqui a gente faz na mao
   mesmo, com busca no vetor.
   =================================================================== */
void consultar_matricula_cruzada(int idx) {
    int ia = buscar_aluno_index(tbmatricula[idx].fk_cpf);
    int ic = buscar_curso_index(tbmatricula[idx].fk_codCurso);
    int it = buscar_turma_index(tbmatricula[idx].fk_codTurma);

    printf("\n===== DETALHES DA MATRICULA =====\n");
    printf("RA: %d\n", tbmatricula[idx].pk_ra);

    printf("\n-- Dados do Aluno --\n");
    if (ia != -1) {
        printf("CPF: %s\n", tbaluno[ia].pk_cpf);
        printf("Nome: %s\n", tbaluno[ia].nome);
        printf("Admissão: %s\n", tbaluno[ia].admissao);
        printf("Data de Nascimento: %s\n", tbaluno[ia].dtNasc);
        printf("Escolaridade: %s\n", tbaluno[ia].escolaridade);
    } else {
        printf("(aluno nao encontrado - CPF guardado: %s)\n", tbmatricula[idx].fk_cpf);
    }

    printf("\n-- Dados do Curso --\n");
    if (ic != -1) {
        printf("Código: %d\n", tbcurso[ic].pk_codCurso);
        printf("Nome: %s\n", tbcurso[ic].nome);
        printf("Carga Horária: %d horas\n", tbcurso[ic].cargaHoraria);
        printf("Modalidade: %s\n", tbcurso[ic].modalidade);
    } else {
        printf("(curso nao encontrado - codigo guardado: %d)\n", tbmatricula[idx].fk_codCurso);
    }

    printf("\n-- Dados da Turma --\n");
    if (it != -1) {
        printf("Código: %d\n", tbturma[it].pk_codTurma);
        printf("Nome da Turma: %s\n", tbturma[it].nomeTurma);
        printf("Quantidade de Alunos: %d\n", tbturma[it].qtdAlunos);
        printf("Turno: %s\n", tbturma[it].turno);
    } else {
        printf("(turma nao encontrada - codigo guardado: %d)\n", tbmatricula[idx].fk_codTurma);
    }
    printf("==================================\n");
}

/* menu novo que eu criei pra escolher qual relatorio mostrar */
void menuRelatorios() {
    printf("***********************************\n");
    printf("* RELATORIOS                      *\n");
    printf("***********************************\n");
    printf("* 1 - Relatório de Alunos         *\n");
    printf("* 2 - Relatório de Cursos         *\n");
    printf("* 3 - Relatório de Turmas         *\n");
    printf("* 4 - Relatório de Matrículas     *\n");
    printf("* 5 - Relatório Geral             *\n");
    printf("* 6 - RETORNAR                    *\n");
    printf("***********************************\n\n");
}


/* ===================================================================
   FUNCAO PRINCIPAL

   Aqui é onde fica o "loop" do programa, ele fica mostrando o menu
   e perguntando o que a pessoa quer fazer até escolher a opção 7
   (finalizar). Ficou bem grande porque cada opção do menu (cadastrar,
   consultar, alterar, excluir, ordenar, imprimir) tem um bocado de
   coisa dentro, mas é só ir lendo aos poucos.
   =================================================================== */
int main() {
    setlocale(LC_ALL, ""); /* isso aqui é pra acentuação funcionar certo no terminal */
    int idx, id_busca;

    do {
        system("clear");
        menu();
        printf("Escolha a opção desejada: ");

        /* o "if" abaixo é pra evitar que o programa quebre se a
           pessoa digitar uma letra no lugar de um numero */
        if (scanf("%d", &op) != 1) {
            limparBuffer();
            continue;
        }
        limparBuffer();
        system("clear");

        switch(op) {

            /* =========================================================
               OPCAO 1 - CADASTRAR
               ========================================================= */
            case 1:
                subMenu("CADASTRAR");
                printf("Escolha a opção desejada: ");
                if (scanf("%d", &sop) != 1) {
                    limparBuffer();
                    continue;
                }
                limparBuffer();
                system("clear");

                switch(sop) {

                    case 1: /* CADASTRAR ALUNO */

                        /* antes de tudo, confere se ja bateu no limite
                           maximo (50) de alunos que o vetor aguenta */
                        if (ida >= max) {
                            printf("Limite máximo de alunos atingido!\n");
                            sleep(2);
                            break;
                        }

                        do {
                            /* esse do-while fica pedindo o CPF até a
                               pessoa digitar um CPF certo (no formato)
                               e que ainda nao esteja cadastrado */
                            do {
                                system("clear");
                                printf("Exemplo: 000.000.000-00\nCPF: ");
                                scanf("%14s", a.pk_cpf);
                                limparBuffer();

                                if (validar_formato_cpf(a.pk_cpf) == false) {
                                    printf("Formato inválido! Use o padrão 000.000.000-00.\n");
                                    sleep(2);
                                    enc = false;
                                    cont = 0; /* forço o cont diferente de 14 pra repetir o loop */
                                    continue;
                                }
                                cont = 14; /* só pra sair do loop, ja que passou na validação */

                                if (ida > 0) {
                                    enc = buscar_aluno_pk_cpf(a.pk_cpf);
                                } else {
                                    enc = false;
                                }

                                if (enc == true) {
                                    printf("CPF já cadastrado!\n");
                                    sleep(2);
                                }
                            } while (cont != 14 || enc == true);

                            /* esse loop garante que o nome nao fica vazio */
                            do {
                                printf("Nome do Aluno: ");
                                fgets(a.nome, sizeof(a.nome), stdin);
                                a.nome[strcspn(a.nome, "\n")] = '\0';
                                if (campo_preenchido(a.nome) == false) {
                                    printf("Nome não pode ser vazio!\n");
                                }
                            } while (campo_preenchido(a.nome) == false);

                            /* data de admissao, com validação de formato */
                            do {
                                printf("Admissão (DD/MM/AAAA): ");
                                scanf("%10s", a.admissao);
                                limparBuffer();
                                if (validar_data(a.admissao) == false) {
                                    printf("Data inválida! Use o formato DD/MM/AAAA.\n");
                                }
                            } while (validar_data(a.admissao) == false);

                            /* data de nascimento, mesma logica */
                            do {
                                printf("Data de Nascimento (DD/MM/AAAA): ");
                                scanf("%10s", a.dtNasc);
                                limparBuffer();
                                if (validar_data(a.dtNasc) == false) {
                                    printf("Data inválida! Use o formato DD/MM/AAAA.\n");
                                }
                            } while (validar_data(a.dtNasc) == false);

                            do {
                                printf("Escolaridade: ");
                                fgets(a.escolaridade, sizeof(a.escolaridade), stdin);
                                a.escolaridade[strcspn(a.escolaridade, "\n")] = '\0';
                                if (campo_preenchido(a.escolaridade) == false) {
                                    printf("Escolaridade não pode ser vazia!\n");
                                }
                            } while (campo_preenchido(a.escolaridade) == false);

                            /* depois de preencher tudo certinho, joga o
                               registro "a" dentro do vetor tbaluno, na
                               posição "ida", e depois soma 1 no ida */
                            tbaluno[ida] = a;
                            ida++;

                            if (ida >= max) {
                                printf("\nLimite máximo de alunos atingido!\n");
                                sleep(2);
                                break;
                            }

                            printf("\nDeseja continuar cadastrando [s/n]: ");
                            scanf(" %c", &resp);
                            limparBuffer();

                        } while ((ida < max) && (tolower(resp) == 's'));
                        break;

                    case 2: /* CADASTRAR CURSO */

                        if (idc >= max) {
                            printf("Limite máximo de cursos atingido!\n");
                            sleep(2);
                            break;
                        }

                        do {
                            do {
                                system("clear");
                                printf("Código do Curso: ");
                                if (scanf("%d", &c.pk_codCurso) != 1) {
                                    limparBuffer();
                                    enc = true; /* forço repetir se digitou algo errado */
                                    continue;
                                }
                                limparBuffer();

                                if (idc > 0) {
                                    enc = buscar_curso_pk_codCurso(c.pk_codCurso);
                                } else {
                                    enc = false;
                                }

                                if (enc == true) {
                                    printf("Código já cadastrado!\n");
                                    sleep(2);
                                }
                            } while (enc == true);

                            do {
                                printf("Nome do Curso: ");
                                fgets(c.nome, sizeof(c.nome), stdin);
                                c.nome[strcspn(c.nome, "\n")] = '\0';
                                if (campo_preenchido(c.nome) == false) {
                                    printf("Nome não pode ser vazio!\n");
                                }
                            } while (campo_preenchido(c.nome) == false);

                            printf("Carga Horária: ");
                            scanf("%d", &c.cargaHoraria);
                            limparBuffer();

                            do {
                                printf("Modalidade: ");
                                scanf("%19s", c.modalidade);
                                limparBuffer();
                                if (campo_preenchido(c.modalidade) == false) {
                                    printf("Modalidade não pode ser vazia!\n");
                                }
                            } while (campo_preenchido(c.modalidade) == false);

                            tbcurso[idc] = c;
                            idc++;

                            if (idc >= max) {
                                printf("\nLimite máximo de cursos atingido!\n");
                                sleep(2);
                                break;
                            }

                            printf("\nDeseja continuar cadastrando [s/n]: ");
                            scanf(" %c", &resp);
                            limparBuffer();

                        } while ((idc < max) && (tolower(resp) == 's'));
                        break;

                    case 3: /* CADASTRAR TURMA */

                        if (idt >= max) {
                            printf("Limite máximo de turmas atingido!\n");
                            sleep(2);
                            break;
                        }

                        do {
                            do {
                                system("clear");
                                printf("Código da Turma: ");
                                if (scanf("%d", &t.pk_codTurma) != 1) {
                                    limparBuffer();
                                    enc = true;
                                    continue;
                                }
                                limparBuffer();

                                if (idt > 0) {
                                    enc = buscar_turma_pk_codTurma(t.pk_codTurma);
                                } else {
                                    enc = false;
                                }

                                if (enc == true) {
                                    printf("Código já cadastrado!\n");
                                    sleep(2);
                                }
                            } while (enc == true);

                            do {
                                printf("Nome da Turma: ");
                                fgets(t.nomeTurma, sizeof(t.nomeTurma), stdin);
                                t.nomeTurma[strcspn(t.nomeTurma, "\n")] = '\0';
                                if (campo_preenchido(t.nomeTurma) == false) {
                                    printf("Nome não pode ser vazio!\n");
                                }
                            } while (campo_preenchido(t.nomeTurma) == false);

                            printf("Quantidade de Alunos: ");
                            scanf("%d", &t.qtdAlunos);
                            limparBuffer();

                            do {
                                printf("Turno: ");
                                scanf("%19s", t.turno);
                                limparBuffer();
                                if (campo_preenchido(t.turno) == false) {
                                    printf("Turno não pode ser vazio!\n");
                                }
                            } while (campo_preenchido(t.turno) == false);

                            tbturma[idt] = t;
                            idt++;

                            if (idt >= max) {
                                printf("\nLimite máximo de turmas atingido!\n");
                                sleep(2);
                                break;
                            }

                            printf("\nDeseja continuar cadastrando [s/n]: ");
                            scanf(" %c", &resp);
                            limparBuffer();

                        } while ((idt < max) && (tolower(resp) == 's'));
                        break;

                    case 4: /* CADASTRAR MATRICULA */

                        if (idm >= max) {
                            printf("Limite máximo de matrículas atingido!\n");
                            sleep(2);
                            break;
                        }

                        /* só deixa cadastrar matricula se já existir
                           pelo menos 1 aluno, 1 curso e 1 turma, porque
                           a matricula depende dessas 3 tabelas (FK) */
                        if ((ida > 0) && (idc > 0) && (idt > 0)) {
                            do {
                                do {
                                    system("clear");
                                    printf("Registro do Aluno (RA): ");
                                    scanf("%d", &m.pk_ra);
                                    limparBuffer();

                                    if (idm > 0) {
                                        enc = buscar_matricula_pk_ra(m.pk_ra);
                                    } else {
                                        enc = false;
                                    }

                                    if (enc == true) {
                                        printf("Registro do aluno (RA) já foi cadastrado!\n");
                                        sleep(2);
                                    }
                                } while (enc == true);

                                /* esses do-while abaixo confirmam que o
                                   CPF, o codigo da turma e o codigo do
                                   curso digitados realmente existem nas
                                   tabelas (senão a matricula ficaria
                                   "solta", sem ligação com nada) */
                                do {
                                    printf("CPF do Aluno Existente: ");
                                    scanf("%14s", m.fk_cpf);
                                    limparBuffer();
                                    enc_fk = buscar_aluno_pk_cpf(m.fk_cpf);
                                    if (enc_fk == false) {
                                        printf("CPF não cadastrado!\n");
                                    }
                                } while (enc_fk == false);

                                do {
                                    printf("Código da Turma Existente: ");
                                    scanf("%d", &m.fk_codTurma);
                                    limparBuffer();
                                    enc_fk = buscar_turma_pk_codTurma(m.fk_codTurma);
                                    if (enc_fk == false) {
                                        printf("Turma não cadastrada!\n");
                                    }
                                } while (enc_fk == false);

                                do {
                                    printf("Código do Curso Existente: ");
                                    scanf("%d", &m.fk_codCurso);
                                    limparBuffer();
                                    enc_fk = buscar_curso_pk_codCurso(m.fk_codCurso);
                                    if (enc_fk == false) {
                                        printf("Curso não cadastrado!\n");
                                    }
                                } while (enc_fk == false);

                                tbmatricula[idm] = m;
                                idm++;

                                if (idm >= max) {
                                    printf("\nLimite máximo de matrículas atingido!\n");
                                    sleep(2);
                                    break;
                                }

                                printf("\nDeseja continuar cadastrando [s/n]: ");
                                scanf(" %c", &resp);
                                limparBuffer();

                            } while ((idm < max) && (tolower(resp) == 's'));
                        } else {
                            printf("Erro: Certifique-se de ter Alunos, Cursos e Turmas cadastrados antes.\n");
                            sleep(3);
                        }
                        break;
                }
                break;

            /* =========================================================
               OPCAO 2 - CONSULTAR

               Aqui a gente só pede a chave (CPF, codigo ou RA) e
               mostra o registro se achar.
               ========================================================= */
            case 2:
                subMenu("CONSULTAR");
                printf("Escolha a opção desejada: ");
                scanf("%d", &sop);
                limparBuffer();
                system("clear");

                if (sop == 1) {
                    /* consultar aluno pelo CPF */
                    printf("Digite o CPF para buscar: ");
                    scanf("%14s", cpf);
                    limparBuffer();

                    idx = buscar_aluno_index(cpf);
                    if (idx != -1) {
                        printf("\nAluno Encontrado:\n");
                        printf("CPF: %s\n", tbaluno[idx].pk_cpf);
                        printf("Nome: %s\n", tbaluno[idx].nome);
                        printf("Admissão: %s\n", tbaluno[idx].admissao);
                        printf("Nascimento: %s\n", tbaluno[idx].dtNasc);
                        printf("Escolaridade: %s\n", tbaluno[idx].escolaridade);
                    } else {
                        printf("Aluno não encontrado.\n");
                    }

                } else if (sop == 2) {
                    /* consultar curso pelo codigo */
                    printf("Digite o Código do Curso: ");
                    scanf("%d", &id_busca);
                    limparBuffer();

                    idx = buscar_curso_index(id_busca);
                    if (idx != -1) {
                        printf("\nCurso Encontrado:\n");
                        printf("Código: %d\n", tbcurso[idx].pk_codCurso);
                        printf("Nome: %s\n", tbcurso[idx].nome);
                        printf("Carga Horária: %d\n", tbcurso[idx].cargaHoraria);
                        printf("Modalidade: %s\n", tbcurso[idx].modalidade);
                    } else {
                        printf("Curso não encontrado.\n");
                    }

                } else if (sop == 3) {
                    /* consultar turma pelo codigo */
                    printf("Digite o Código da Turma: ");
                    scanf("%d", &id_busca);
                    limparBuffer();

                    idx = buscar_turma_index(id_busca);
                    if (idx != -1) {
                        printf("\nTurma Encontrada:\n");
                        printf("Código: %d\n", tbturma[idx].pk_codTurma);
                        printf("Nome: %s\n", tbturma[idx].nomeTurma);
                        printf("Qtd Alunos: %d\n", tbturma[idx].qtdAlunos);
                        printf("Turno: %s\n", tbturma[idx].turno);
                    } else {
                        printf("Turma não encontrada.\n");
                    }

                } else if (sop == 4) {
                    /* consultar matricula pelo RA - aqui eu chamo a
                       funcao de consulta cruzada, que ja mostra o
                       nome do aluno, curso e turma junto */
                    printf("Digite o RA da Matrícula: ");
                    scanf("%d", &id_busca);
                    limparBuffer();

                    idx = buscar_matricula_index(id_busca);
                    if (idx != -1) {
                        consultar_matricula_cruzada(idx);
                    } else {
                        printf("Matrícula não encontrada.\n");
                    }
                }

                printf("\nPressione ENTER para continuar...");
                getchar();
                break;

            /* =========================================================
               OPCAO 3 - ALTERAR

               A logica aqui é: busca o registro pela chave, e se
               achar, vai perguntando campo por campo. Se a pessoa só
               apertar ENTER sem digitar nada, o campo continua com o
               valor antigo (não troca). Pros campos numéricos, eu
               combinei de usar o numero -1 como "deixa como tava".
               ========================================================= */
            case 3:
                subMenu("ALTERAR");
                printf("Escolha a opção desejada: ");
                scanf("%d", &sop);
                limparBuffer();
                system("clear");

                if (sop == 1) { /* ALTERAR ALUNO */
                    printf("Digite o CPF do Aluno a ser alterado: ");
                    scanf("%14s", cpf);
                    limparBuffer();

                    idx = buscar_aluno_index(cpf);
                    if (idx != -1) {
                        char buffer[max]; /* uso essa variavel temporaria pra ler o que a pessoa digitou */

                        printf("Novo Nome (Atual: %s) [ENTER para manter]: ", tbaluno[idx].nome);
                        fgets(buffer, sizeof(buffer), stdin);
                        buffer[strcspn(buffer, "\n")] = '\0';
                        if (campo_preenchido(buffer) == true) {
                            strcpy(tbaluno[idx].nome, buffer);
                        }

                        printf("Nova Admissão (Atual: %s) [ENTER p/ manter, DD/MM/AAAA]: ", tbaluno[idx].admissao);
                        fgets(buffer, sizeof(buffer), stdin);
                        buffer[strcspn(buffer, "\n")] = '\0';
                        if (campo_preenchido(buffer) == true) {
                            if (validar_data(buffer) == true) {
                                strcpy(tbaluno[idx].admissao, buffer);
                            } else {
                                printf("Data inválida, mantendo valor anterior.\n");
                            }
                        }

                        printf("Nova Data de Nascimento (Atual: %s) [ENTER p/ manter, DD/MM/AAAA]: ", tbaluno[idx].dtNasc);
                        fgets(buffer, sizeof(buffer), stdin);
                        buffer[strcspn(buffer, "\n")] = '\0';
                        if (campo_preenchido(buffer) == true) {
                            if (validar_data(buffer) == true) {
                                strcpy(tbaluno[idx].dtNasc, buffer);
                            } else {
                                printf("Data inválida, mantendo valor anterior.\n");
                            }
                        }

                        printf("Nova Escolaridade (Atual: %s) [ENTER para manter]: ", tbaluno[idx].escolaridade);
                        fgets(buffer, sizeof(buffer), stdin);
                        buffer[strcspn(buffer, "\n")] = '\0';
                        if (campo_preenchido(buffer) == true) {
                            strcpy(tbaluno[idx].escolaridade, buffer);
                        }

                        printf("\nDados alterados com sucesso!\n");
                    } else {
                        printf("Aluno não encontrado.\n");
                    }

                } else if (sop == 2) { /* ALTERAR CURSO */
                    printf("Digite o Código do Curso a ser alterado: ");
                    scanf("%d", &id_busca);
                    limparBuffer();

                    idx = buscar_curso_index(id_busca);
                    if (idx != -1) {
                        char buffer[max];
                        int novaCarga;

                        printf("Novo Nome do Curso (Atual: %s) [ENTER para manter]: ", tbcurso[idx].nome);
                        fgets(buffer, sizeof(buffer), stdin);
                        buffer[strcspn(buffer, "\n")] = '\0';
                        if (campo_preenchido(buffer) == true) {
                            strcpy(tbcurso[idx].nome, buffer);
                        }

                        printf("Nova Carga Horária (Atual: %d) [-1 para manter]: ", tbcurso[idx].cargaHoraria);
                        scanf("%d", &novaCarga);
                        limparBuffer();
                        if (novaCarga != -1) {
                            tbcurso[idx].cargaHoraria = novaCarga;
                        }

                        printf("Nova Modalidade (Atual: %s) [ENTER para manter]: ", tbcurso[idx].modalidade);
                        fgets(buffer, sizeof(buffer), stdin);
                        buffer[strcspn(buffer, "\n")] = '\0';
                        if (campo_preenchido(buffer) == true) {
                            strcpy(tbcurso[idx].modalidade, buffer);
                        }

                        printf("\nDados alterados com sucesso!\n");
                    } else {
                        printf("Curso não encontrado.\n");
                    }

                } else if (sop == 3) { /* ALTERAR TURMA */
                    printf("Digite o Código da Turma a ser alterada: ");
                    scanf("%d", &id_busca);
                    limparBuffer();

                    idx = buscar_turma_index(id_busca);
                    if (idx != -1) {
                        char buffer[max];
                        int novaQtd;

                        printf("Novo Nome da Turma (Atual: %s) [ENTER para manter]: ", tbturma[idx].nomeTurma);
                        fgets(buffer, sizeof(buffer), stdin);
                        buffer[strcspn(buffer, "\n")] = '\0';
                        if (campo_preenchido(buffer) == true) {
                            strcpy(tbturma[idx].nomeTurma, buffer);
                        }

                        printf("Nova Quantidade de Alunos (Atual: %d) [-1 para manter]: ", tbturma[idx].qtdAlunos);
                        scanf("%d", &novaQtd);
                        limparBuffer();
                        if (novaQtd != -1) {
                            tbturma[idx].qtdAlunos = novaQtd;
                        }

                        printf("Novo Turno (Atual: %s) [ENTER para manter]: ", tbturma[idx].turno);
                        fgets(buffer, sizeof(buffer), stdin);
                        buffer[strcspn(buffer, "\n")] = '\0';
                        if (campo_preenchido(buffer) == true) {
                            strcpy(tbturma[idx].turno, buffer);
                        }

                        printf("\nDados alterados com sucesso!\n");
                    } else {
                        printf("Turma não encontrada.\n");
                    }

                } else if (sop == 4) { /* ALTERAR MATRICULA */
                    printf("Digite o RA da Matrícula a ser alterada: ");
                    scanf("%d", &id_busca);
                    limparBuffer();

                    idx = buscar_matricula_index(id_busca);
                    if (idx != -1) {
                        char buffer[15];
                        int novoCod;

                        printf("Novo CPF do Aluno (Atual: %s) [ENTER para manter]: ", tbmatricula[idx].fk_cpf);
                        fgets(buffer, sizeof(buffer), stdin);
                        buffer[strcspn(buffer, "\n")] = '\0';
                        if (campo_preenchido(buffer) == true) {
                            if (buscar_aluno_pk_cpf(buffer) == true) {
                                strcpy(tbmatricula[idx].fk_cpf, buffer);
                            } else {
                                printf("CPF não cadastrado! Mantendo valor anterior.\n");
                            }
                        }

                        printf("Novo Código da Turma (Atual: %d) [-1 para manter]: ", tbmatricula[idx].fk_codTurma);
                        scanf("%d", &novoCod);
                        limparBuffer();
                        if (novoCod != -1) {
                            if (buscar_turma_pk_codTurma(novoCod) == true) {
                                tbmatricula[idx].fk_codTurma = novoCod;
                            } else {
                                printf("Turma não cadastrada! Mantendo valor anterior.\n");
                            }
                        }

                        printf("Novo Código do Curso (Atual: %d) [-1 para manter]: ", tbmatricula[idx].fk_codCurso);
                        scanf("%d", &novoCod);
                        limparBuffer();
                        if (novoCod != -1) {
                            if (buscar_curso_pk_codCurso(novoCod) == true) {
                                tbmatricula[idx].fk_codCurso = novoCod;
                            } else {
                                printf("Curso não cadastrado! Mantendo valor anterior.\n");
                            }
                        }

                        printf("\nMatrícula alterada com sucesso!\n");
                    } else {
                        printf("Matrícula não encontrada.\n");
                    }
                }
                sleep(2);
                break;

            /* =========================================================
               OPCAO 4 - EXCLUIR

               Pra excluir, primeiro busco o indice pela chave. Se
               achar, e for aluno/curso/turma, antes de excluir eu
               confiro se tem alguma matricula usando aquele registro
               (isso é pra nao deixar uma matricula "perdida", apontando
               pra um aluno ou curso que nao existe mais). Se nao tiver
               nenhuma matricula vinculada, ai sim eu deixo excluir.

               Pra excluir do vetor, eu fiz um for que pega cada
               posição depois da que vou excluir e "desce" ela uma
               casa pra tras, tipo um efeito cascata, e no final
               diminuo o contador (ida, idc, idt ou idm).
               ========================================================= */
            case 4:
                subMenu("EXCLUIR");
                printf("Escolha a opção desejada: ");
                scanf("%d", &sop);
                limparBuffer();
                system("clear");

                if (sop == 1) { /* EXCLUIR ALUNO */
                    printf("Digite o CPF do Aluno a ser excluído: ");
                    scanf("%14s", cpf);
                    limparBuffer();

                    idx = buscar_aluno_index(cpf);
                    if (idx != -1) {
                        if (matricula_vinculada_aluno(cpf) == true) {
                            printf("Não é possível excluir: existe matrícula vinculada a este aluno!\n");
                        } else {
                            int i;
                            for (i = idx; i < ida - 1; i++) {
                                tbaluno[i] = tbaluno[i + 1];
                            }
                            ida--;
                            printf("Aluno excluído com sucesso!\n");
                        }
                    } else {
                        printf("Aluno não encontrado.\n");
                    }

                } else if (sop == 2) { /* EXCLUIR CURSO */
                    printf("Digite o Código do Curso a ser excluído: ");
                    scanf("%d", &id_busca);
                    limparBuffer();

                    idx = buscar_curso_index(id_busca);
                    if (idx != -1) {
                        if (matricula_vinculada_curso(id_busca) == true) {
                            printf("Não é possível excluir: existe matrícula vinculada a este curso!\n");
                        } else {
                            int i;
                            for (i = idx; i < idc - 1; i++) {
                                tbcurso[i] = tbcurso[i + 1];
                            }
                            idc--;
                            printf("Curso excluído com sucesso!\n");
                        }
                    } else {
                        printf("Curso não encontrado.\n");
                    }

                } else if (sop == 3) { /* EXCLUIR TURMA */
                    printf("Digite o Código da Turma a ser excluída: ");
                    scanf("%d", &id_busca);
                    limparBuffer();

                    idx = buscar_turma_index(id_busca);
                    if (idx != -1) {
                        if (matricula_vinculada_turma(id_busca) == true) {
                            printf("Não é possível excluir: existe matrícula vinculada a esta turma!\n");
                        } else {
                            int i;
                            for (i = idx; i < idt - 1; i++) {
                                tbturma[i] = tbturma[i + 1];
                            }
                            idt--;
                            printf("Turma excluída com sucesso!\n");
                        }
                    } else {
                        printf("Turma não encontrada.\n");
                    }

                } else if (sop == 4) { /* EXCLUIR MATRICULA */
                    /* a matricula nao precisa de verificação de
                       vinculo porque nenhuma outra tabela depende
                       dela, ela é a "ultima da fila" */
                    printf("Digite o RA da Matrícula a ser excluída: ");
                    scanf("%d", &id_busca);
                    limparBuffer();

                    idx = buscar_matricula_index(id_busca);
                    if (idx != -1) {
                        int i;
                        for (i = idx; i < idm - 1; i++) {
                            tbmatricula[i] = tbmatricula[i + 1];
                        }
                        idm--;
                        printf("Matrícula excluída com sucesso!\n");
                    } else {
                        printf("Matrícula não encontrada.\n");
                    }
                }
                sleep(2);
                break;

            /* =========================================================
               OPCAO 5 - ORDENAR
               ========================================================= */
            case 5: {
                int idop;
                int entidade;

                system("clear");
                submenuOrdenar();
                printf("Escolha a opção desejada: ");
                scanf("%d", &sop);
                limparBuffer();
                system("clear");

                idop = sop; /* 1 = crescente, 2 = decrescente */

                if (idop == 1 || idop == 2) {
                    subMenu("ORDENAR");
                    printf("Escolha a opção desejada: ");
                    scanf("%d", &sop);
                    limparBuffer();

                    entidade = sop; /* 1-aluno, 2-curso, 3-turma, 4-matricula */

                    if (entidade >= 1 && entidade <= 4) {
                        submenuOpcaoOrdenar(entidade);
                        printf("Escolha a opção desejada: ");
                        scanf("%d", &sop);
                        limparBuffer();

                        if (sop > 0 && sop < 3) {
                            ordenar(idop, entidade, sop);
                            printf("Lista ordenada com sucesso! \n");
                        } else {
                            if (sop != 3) {
                                printf("Opção inválida!\n");
                            }
                        }

                        if (sop != 3) {
                            sleep(2);
                        }
                    }
                }
                break;
            }

            /* =========================================================
               OPCAO 6 - IMPRIMIR / RELATORIOS
               ========================================================= */
            case 6:
                system("clear");
                menuRelatorios();
                printf("Escolha a opção desejada: ");
                scanf("%d", &sop);
                limparBuffer();

                if ((sop > 0) && (sop < 6)) {
                    imprimir(sop);
                    printf("Pressione ENTER para voltar...");
                    getchar();
                }
                break;
        }

    } while (op != 7); /* só sai do programa quando escolher FINALIZAR */

    system("clear");
    printf("Sistema finalizado com sucesso!\n");

    return 0;
}