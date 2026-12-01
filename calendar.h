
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



#ifndef CALENDAR_H
#define CALENDAR_H

typedef unsigned long re_size_t;

typedef struct{
    int day;
    int month;
    int year;
} Date; 

void printNumeratedDays(int day, int month_days, int date_day, int date_month, int date_year, int current_day, int current_month, int current_year);
void printWeekdays();
void printHeader(int month, int year);
int isLeap(int year);
int daysInMonth(int month, int year);
int getWeekday(int day, int month, int year);


#endif
