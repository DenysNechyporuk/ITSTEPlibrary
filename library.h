#pragma once
#include <iostream>
#include <fstream>

using std::cout;
using std::cin;
using std::endl;
using std::string;
using std::ifstream;
using std::ofstream;
using std::fstream;


const string FILENAME = "library.dat";


enum SourceType {
    BOOK = 1,
    JOURNAL = 2,
    NEWSPAPER = 3
};


struct Source {
    SourceType type;        
    char title[100];       
    char author[100];       
    char genre[50];      
    int  year;              
};


void addSource(); //додати

void viewAll(); // вивести всі

void deleteSource(); //видалити

void sortSources(); //сортувати

void searchBook(); //пошук(книжка)

void searchJournal(); // пошук журналу

void filterByAuthor(); // фільтр за автором

void filterByGenre(); //фільтр за жанром

void filterJournalsByYear(); //фільтр журналів по рокам

void countByGenre(); //кількість в деякому жанрі

void deleteNewspapersByYear(); //видалити за певними роками

void fillTestData(); //заповнення тестовими даними