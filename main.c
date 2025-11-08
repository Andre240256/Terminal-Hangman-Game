#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/types.h>
#include <time.h>
#include <sqlite3.h>


typedef struct gameSts{
    int life;
    char tries[10];
    char * word;
    int len;
    int * right;
} Sts;

enum{
    false,
    true
};


//DRAWINGS IN THE SCREEN
void printTXT(char * filename);
void drawHangman(Sts * status);

//Lottery
char * getRandowWord();

//Main loop Functions
void initNewTry(Sts * status);
char getNewChar(Sts * status);
int correctTry(Sts * status, char tentativa);

//Initials check
void validOperation(char * op);

//Init
Sts * initStatus();

//End Game FUnction
void winner(Sts * status);

int main()
{
    printTXT("startMsg");

    char operation;

    fflush(stdin);
    scanf(" %c", &operation);
    
    validOperation(&operation);

    if(operation == 'Q'){
        printTXT("thanksMsg");
        return 0;
    }

    Sts * status = initStatus();
    status->word = getRandowWord();
    status->len = strlen(status->word);
    status->right = malloc(sizeof(int) * status->len);

    int i;
    for(i = 0; i < status->len; i++)
        status->right[i] = false;

    //main game loop
    int won = false;
    while(status->life)
    {
        initNewTry(status);
        char tentativa = getNewChar(status);

        if(!correctTry(status, tentativa))
            status->life--;

        won = true;
        for(i = 0; i < strlen(status->word); i++)
            if(!status->right[i])
                won = false;
        if(won) break;
    }

    if(won){
        winner(status);
    }
    else{
        printf("Looks like someone is not that smart...\nthe word was: %s\n", status->word);
    }

    free(status->word);
    free(status->right);
    free(status);
    return 0;
}


//Drawings on the Terminal
void printTXT(char * filename)
{
    size_t len = strlen("ASCIIdrawings/") + strlen(filename) + strlen(".txt") + 1;
    char * aux = malloc(len);
    aux[0] = '\0';

    strcpy(aux, "ASCIIdrawings/");
    strcat(aux, filename);
    strcat(aux, ".txt");

    FILE * fp = fopen(aux,"r");
    if(!fp){
        printf("Erro, Arquivo Não encontrado!\n");
        exit(1);
    }


    char * line = NULL;
    size_t size = 0;
    ssize_t chacters_read;
    while((chacters_read = getline(&line, &size, fp)) != -1)
        printf("%s", line);
    printf("\n\n");

    fclose(fp);
    free(line);
    free(aux);
}

void drawHangman(Sts * status)
{
    size_t need = sizeof(char) + strlen("hearts") + 1;
        char * aux = malloc(need);
        aux[0] = '\0';
        char aux1[2];
        aux1[0] = (char)(status->life + '0');
        aux1[1] = '\0';
        strcat(aux, aux1);
        strcat(aux, "hearts");

        printTXT(aux);
        free(aux);
}

//Main loop functions

void initNewTry(Sts * status)
{
    drawHangman(status);
        int i;
        for(i = 0; i < status->len; i++){
            if(status->right[i])
                printf("%c ", status->word[i]);
            else
                printf("_ ");
        }
        printf("  ||  Tentativas anteriores:");

        for(i = 0; i < strlen(status->tries); i++)
            printf(" %c", status->tries[i]);
        printf("\n");
}

char getNewChar(Sts * status)
{
    int i;
    char tentativa;
        printf("Digite sua nova tentativa: ");
        scanf(" %c", &tentativa);
        int tentativa_repetida = false;

        while (true) {
            tentativa_repetida = false;
            for (i = 0; i < strlen(status->tries); i++) {
                if (tentativa == tolower(status->tries[i])) {
                    tentativa_repetida = true;
                    break;
                }
            }
            if (!tentativa_repetida) break;
            printf("\nVoce ja tentou esta letra! Digite outra: ");
            scanf(" %c", &tentativa);
            tentativa = tolower(tentativa);
        }
        
        char tent[2];
        tent[0] = tentativa;
        tent[1] = '\0';
        strcat(status->tries, tent);
    return tentativa;
}

int correctTry(Sts * status, char tentativa)
{
    int i;
    int count = 0;
        for(i = 0; i < strlen(status->word); i++)
            if(tentativa == status->word[i]){
                status->right[i] = true;
                count++;
            }
    return count;
}

//initial Check

void validOperation(char * op)
{
    *op = toupper(*op);

    while(*op != 'Y' && *op != 'Q'){
        printf("Operação não valida, por favor digite sua opcao novamente: ");
        scanf(" %c", op);
        *op = toupper(*op);
    }
}

//Lottery
char * getRandowWord()
{
    sqlite3 * db;
    sqlite3_stmt * res;
    char * word = NULL;

    int rc = sqlite3_open("hangman.db", &db);
    if(rc != SQLITE_OK){
        printf("Cannot open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        exit(1);
    }

    const char * sql = "SELECT word FROM words ORDER BY RANDOM() LIMIT 1;";
    rc = sqlite3_prepare_v2(db, sql, -1, &res, 0);
    if(rc != SQLITE_OK){
        printf("ERROR, Failed to Preapare the statement: %s\n", sqlite3_errmsg(db));
        exit(1);
    }
    rc = sqlite3_step(res);

    if(rc == SQLITE_ROW){
        const unsigned char * text = sqlite3_column_text(res, 0);
        word = strdup((const char *)text);
    }
    else{
        printf("ERROR::No word found in database.\n");
        exit(1);
    }

    sqlite3_finalize(res);
    sqlite3_close(db);

    return word;
}

//Init
Sts * initStatus()
{
    Sts * status = malloc(sizeof(Sts));
    status->life = 5;
    status->word = NULL;
    status->tries[0] = '\0';
    status->right = NULL;
    int len = 0;
    return status;
}

//End Game functions
void winner(Sts * status)
{
    int i;
    drawHangman(status);
    for(i = 0; i < status->len; i++){
        if(status->right[i])
            printf("%c ", status->word[i]);
        else
            printf("_ ");
    }
    printf("  ||  Tentativas anteriores:");

    for(i = 0; i < strlen(status->tries); i++)
        printf(" %c", status->tries[i]);
    printf("\n");
    printTXT("congrats");
}
