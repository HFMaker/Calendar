/*
Calendar - a "cal" clone made in C
Copyright (C) 2026  HFMaker

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your opinion) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include <stdio.h>
#include <time.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include "calendar.h"

/*
 *TODO: agregar un parser para parsear el input
 (hasta el momento no me ha hecho falta para las pruebas)
 *
 * */


// comentario de prueba

void printHelpMessage(void){

    puts("");
    puts("How to use this goofy ahh tool:");
    puts("hf-cal [option] [[[day] month] year]");
    puts("hf-cal [option] <timestamp|monthname>");
    puts("");
    puts("Yes, right now you can only use an option at a time");
    puts("");
    puts("Display a calendar or something (idk)");
    puts("Without arguments, display the current month.");
    puts("");

    puts("Options:");
    puts("-1, --one             show only a single month (default)");
    puts("-3, --three           show three months spanning the date");
    puts("-n, --months <num>    show num months starting with date's month");
    puts("-m, --monday          Monday as first day of week (the default is Sunday btw");
    puts("-y, --year            show the whole year");
    puts("-Y, --twelve          show the next twelve months");
    puts("");
 

    puts("-h, --help            display this help");
    puts("-V, --version         display version");
    puts("");

    puts("For more details, uh... I don't know.");

}

void printVersionMessage(void){puts("~~~ hf-cal made by \033[31mHFMaker\033[0m 1.2.4 ~~~");}

int re_tolower(char string[]){

    //char name[] = "KIRITO"
    //re_tolower(name);
    //printf("%s\n", name); -> kirito
    
    int i = 0;
    int j = (int) string[i];
    
    while (string[i] != '\0'){

    j = (int) string[i]; 
    if (string[i] >= 65 && string[i] <= 90){ j += 32;}
    string[i] = (char)j;
    i++;
    }

    return 0;
}

int main(int argc, char **argv){
    
    int UME = 0; //Unknown month error;

    time_t currentDate = time(NULL); //Get the Epoch time (seconds that have passed since January 1st, 1970) 

    struct tm *t = localtime(&currentDate); 

    /*Store the date on a pointer to tm (standard struct for time) and copy all the important values to two
    Date structs (one for the modified date and another one for the current date)


    */

    Date date = {
        t->tm_mday,
        t->tm_mon + 1,
        t->tm_year + 1900
    };

   Date today = {

        t->tm_mday,
        t->tm_mon + 1,
        t->tm_year + 1900


   }; 

   
    static const char *mn[12] = {"january", "february", "march", "april", "may", "june", "july",  // mn -> months name
                        "august", "september", "october", "november", "december"};

    static const char *mn_short[12] = {"jan", "feb", "mar", "apr", "may", "jun", "jul", "aug", "sep", "oct", "nov", "dec"};
    

    for (int i = 0; argv[i] != NULL; i++){
        if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i] , "--help") == 0) {printHelpMessage(); return 0;}
        else if (strcmp(argv[i], "-V") == 0 || strcmp(argv[i] , "--version") == 0) {printVersionMessage(); return 0;}

        
    }

    for (int i = 0; i < 12 && argc >= 2; i++){
        re_tolower(argv[1]);
        if (strcmp(argv[1], mn[i]) == 0){ date.month = i + 1; UME = 0; break;}
        if (strcmp(argv[1], mn_short[i]) == 0){mn_short[i] = mn[i]; date.month = i + 1; UME = 0; break;}
        else UME = 1; 
    }

    if (argc >= 3 && argv[2] != NULL){
        int i = atoi(argv[2]);
        if (i > 9999 || i < 0) {fprintf(stderr, "hf-cal: illegal year value '%s': Numerical result out of range\n", argv[2]); return 1;}
        else if (i == 0) {fprintf(stderr, "hf-cal: illegal year value: use positive integers\n"); return 1;}
        date.year = i;
    }

    if (UME) {fprintf(stderr, "hf-cal: failed to parse timestamp or unknown month name: %s\n", argv[1]); return 1;}

    int DIM = daysInMonth(date.month, date.year); // DIM -> Days In Month
    int weekday = getWeekday(1, date.month, date.year);
    puts("");
    printHeader(date.month, date.year);
    printWeekdays();
    printNumeratedDays(weekday, DIM, date.day, date.month, date.year, today.day, today.month, today.year);

    
    return 0;
    }
