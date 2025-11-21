#include <stdio.h>
#include <string.h>
#include <Windows.h>
#include <conio.h>
#include <stdbool.h>
#include <unistd.h>
#include <ctype.h>
#include <time.h>

//Global variables
int sec = 1000000;
bool victory = false; bool isEnd = false; 
char words[101][10]; int totalWords = 0;

//Misc functions
void defaultWords();
void updateWordlist();
int randomRange(int min, int max);

//Terminal UI functions
void centeredText(int width, char *string, char space_char){
    int totalspace = (int)((width - strlen(string)) / 2);
    if(totalspace <= 0){
        printf("%s", string);
        return;
    }
    for(int sp = 0; sp < totalspace; sp++){
        printf("%c", space_char);
    }
    printf("%s", string);
    for(int sp = 0; sp < totalspace; sp++){
        printf("%c", space_char);
    }
    printf("\n");
}
void centerMargin(int width, int char_space_length){
    int totalspace = (int)((width - char_space_length)/2);
    if(totalspace <= 0) return;
    for(int sp = 0; sp < totalspace; sp++){
        printf(" ");
    }
}
void centeredRectRow(char string_to_draw[][3], int padding_x, int string_array_count, int total_width){
    int text_len; int total_char = 0;
    char drawText[3];
    //For loops
    int r, pad;

    //Total char width calculation fr fr
    for(int i = 0; i < string_array_count; i++){
        total_char += strlen(string_to_draw[i])+(padding_x*2);
        total_char++;
        total_char++;
    }

    //Top part
    centerMargin(total_width, total_char);
    for(int i = 0; i < string_array_count; i++){
        text_len = strlen(string_to_draw[i])+(padding_x*2);
        printf("┌");
        for(r = 0; r < text_len; r++) printf("─");
        printf("┐");
    }
    printf("\n");

    //Middle part
    centerMargin(total_width, total_char);
    for(int i = 0; i < string_array_count; i++){
        strcpy_s(drawText, sizeof(drawText), string_to_draw[i]);
        printf("│");
        for(pad = 0; pad < padding_x; pad++) printf(" ");
        printf("%s", drawText);
        for(pad = 0; pad < padding_x; pad++) printf(" ");
        printf("│");
    }
    printf("\n");

    //Bottom part
    centerMargin(total_width, total_char);
    for(int i = 0; i < string_array_count; i++){
        text_len = strlen(string_to_draw[i])+(padding_x*2);
        printf("└");
        for(r = 0; r < text_len; r++) printf("─");
        printf("┘");
    }
}
void centeredRectRowCompare(char string_to_draw[][3], char *answer_reference,int padding_x, int string_array_count, int total_width){
    int text_len; int total_char = 0;
    char drawText[3];
    int answer_state[5] = {0, 0, 0, 0, 0}; //0 null, 1 wrong, 2 kinda, 3 right
    char answerDup[6]; strcpy_s(answerDup, sizeof(answerDup), answer_reference);
    int rights = 0;

    //For loops
    int r, pad;

    //Total char width calculation fr fr
    for(int i = 0; i < string_array_count; i++){
        total_char += strlen(string_to_draw[i])+(padding_x*2);
        total_char++;
        total_char++;
        //Compare answer
        for(int c = 0; c < string_array_count; c++){
            //printf("Comparing: %c and %c.\n", string_to_draw[i][0], answerDup[c]);
            if(string_to_draw[i][0] == answerDup[c] && i == c){ 
                answer_state[i] = 3; 
                answerDup[c] = '0';
                rights++;
                //printf("Dup: %s\n", answerDup);
                break;
            } else if(string_to_draw[i][0] == answerDup[c]){
                answer_state[i] = 2;
                answerDup[c] = '0';
                //printf("Dup: %s\n", answerDup);
                break;
            } else {
                answer_state[i] = 1;
            }
        }
    }
    if(rights >= 5) victory = true;

    //Top part
    centerMargin(total_width, total_char);
    for(int i = 0; i < string_array_count; i++){
        if(answer_state[i] == 3) printf("\033[92m");
        if(answer_state[i] == 2) printf("\033[93m");
        if(answer_state[i] == 1) printf("\033[91m");

        text_len = strlen(string_to_draw[i])+(padding_x*2);
        printf("┌");
        for(r = 0; r < text_len; r++) printf("─");
        printf("┐");
    }
    printf("\n");

    //Middle part
    centerMargin(total_width, total_char);
    for(int i = 0; i < string_array_count; i++){
        if(answer_state[i] == 3) printf("\033[92m");
        if(answer_state[i] == 2) printf("\033[93m");
        if(answer_state[i] == 1) printf("\033[91m");

        strcpy_s(drawText, sizeof(drawText), string_to_draw[i]);
        printf("│");
        for(pad = 0; pad < padding_x; pad++) printf(" ");
        printf("%s", drawText);
        for(pad = 0; pad < padding_x; pad++) printf(" ");
        printf("│");
    }
    printf("\n");

    //Bottom part
    centerMargin(total_width, total_char);
    for(int i = 0; i < string_array_count; i++){
        if(answer_state[i] == 3) printf("\033[92m");
        if(answer_state[i] == 2) printf("\033[93m");
        if(answer_state[i] == 1) printf("\033[91m");

        text_len = strlen(string_to_draw[i])+(padding_x*2);
        printf("└");
        for(r = 0; r < text_len; r++) printf("─");
        printf("┘");
    }
}

int main(){
    //Terminal config
    UINT oldcon = GetConsoleOutputCP(); SetConsoleOutputCP(CP_UTF8);
    CONSOLE_SCREEN_BUFFER_INFO consoleScrInfo; int console_width; 
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &consoleScrInfo);
    console_width = consoleScrInfo.srWindow.Right - consoleScrInfo.srWindow.Left + 1;

    //Game settings
    char answer[][3] = { " ", " ", " ", " ", " " };
    int user_tries = 6;

    //Inits
    printf("Warning: do not resize the window of this terminal or the layout will be glitchy.\n");
    printf("If you already did it. Just tap or click the SPACE bar to exit\n\n");
    centeredText(console_width, "--> SIMPLE WORDLE [Press ESC to exit] <--", '-');
    printf("\n"); defaultWords();
    //Picking the word
    int wordIndex = randomRange(0, totalWords-1);
    char the_word[6]; strcpy_s(the_word, sizeof(the_word), words[wordIndex]);

    //Game varriables
    int keypress = 0; bool keypressed = false;
    bool isBack = false; bool isDone = false;
    bool isForceExit = false;
    int letterIndex = 0;
    printf("\033[?25l"); //Hide cursor
    while(true){
        if(_kbhit()){
            keypress = _getch();
            //printf("You pressed: %d\n", keypress);
            if(keypress == 27 || keypress == 32){  isForceExit = true; break; }
            if(keypress >= 97 && keypress <= 122) keypressed = true;
            if(keypress == 8 && letterIndex > 0) isBack = true;
            if(keypress == 13 && letterIndex == 5) isDone = true;
        }
        if(keypressed && letterIndex < 5 && keypress != 8){
            if(letterIndex <= 4 && keypress >= 97 && keypress <= 122) answer[letterIndex][0] = toupper(keypress);
            if(letterIndex <= 4 && keypress >= 97 && keypress <= 122)letterIndex++;
            keypressed = false;
            keypress = 0;
        } else if(isBack && letterIndex > 0){
            letterIndex--;
            answer[letterIndex][0] = ' ';
            isBack = false;
            keypress = 0;
        }
        
        //Draw
        fflush(stdin);
        keypress = 0;
        centeredRectRow(answer, 1, 5, console_width);
        usleep(0.01*sec);
        printf("\033[2A\r");
        if(isDone) centeredRectRowCompare(answer, the_word, 1, 5, console_width);
        printf("\033[0m");

        //Submitting
        if(isDone && letterIndex == 5){
            answer[0][0] = ' ';
            answer[1][0] = ' ';
            answer[2][0] = ' ';
            answer[3][0] = ' ';
            answer[4][0] = ' ';
            letterIndex = 0;
            printf("\n");
            user_tries--;
            if(user_tries <= 0) isEnd = true;
            isDone = false;
        }
        
        //Victory
        if(victory){
            printf("\n\n");
            centeredText(console_width, "You got the word right! Good Job.", ' ');
            break;
        }
        
        if(isEnd){
            printf("\n\n");
            char text1[150];
            sprintf(text1, "You tried atleast... The word was %s.", the_word);
            centeredText(console_width, text1, ' ');
            break;
        }
    }

    //ENDING
    printf("\033[?25h"); //Show cursor
    SetConsoleOutputCP(oldcon);
    printf("\033[0m\n");
    if(isForceExit) printf("\n\n");
    return 0;
}

void defaultWords(){
    strcpy_s(words[0], sizeof(words[0]), "APPLE"); strcpy_s(words[1], sizeof(words[1]), "HOUSE");
    strcpy_s(words[2], sizeof(words[2]), "WATER"); strcpy_s(words[3], sizeof(words[3]), "BREAD");
    strcpy_s(words[4], sizeof(words[4]), "CHAIR"); strcpy_s(words[5], sizeof(words[5]), "PLANT");
    strcpy_s(words[6], sizeof(words[6]), "LIGHT"); strcpy_s(words[7], sizeof(words[7]), "SMILE");
    strcpy_s(words[8], sizeof(words[8]), "SWEET"); strcpy_s(words[9], sizeof(words[9]), "GRASS");
    strcpy_s(words[10], sizeof(words[10]), "MUSIC"); strcpy_s(words[11], sizeof(words[11]), "STONE");
    strcpy_s(words[12], sizeof(words[12]), "STARS"); strcpy_s(words[13], sizeof(words[13]), "CLOUD");
    strcpy_s(words[14], sizeof(words[14]), "HEART"); strcpy_s(words[15], sizeof(words[15]), "SHIRT");
    strcpy_s(words[16], sizeof(words[16]), "DRINK"); strcpy_s(words[17], sizeof(words[17]), "SLEEP");
    strcpy_s(words[18], sizeof(words[18]), "SMALL"); strcpy_s(words[19], sizeof(words[19]), "SMART");
    totalWords = 20;
}

void updateWordlist(){
    FILE *file = fopen("wordlist.txt", "r");
    if(file == NULL){
        printf("File not found or corrupted\n");
        return;
    }
    fclose(file);
}

int randomRange(int min, int max){
    srand(time(0));
    return (rand() % (max - min + 1)) + min;
}