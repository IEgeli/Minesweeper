#include <iostream>
#include <string.h>
#include <random>
#include <algorithm> 
using namespace std;



void Spielfeldausgabe(char Spielfeld[9][9]){    // Ausgabefunktion definieren

    for (int i = 0; i < 9; i++)
    {
        cout<<"\t";
        for (int j = 0; j < 9; j++)
        {
            cout<<Spielfeld[i][j];
        }
        cout<<endl;
    }
}

void Logikausgabe(char Logik[9][9]){

    for (int i = 0; i < 9; i++)
    {
        cout<<"\t";                         // Ausgabefunktion definieren
        for (int j = 0; j < 9; j++)
        {
            cout<<Logik[i][j];
        }
        cout<<endl;
    }
}


int main(){

    const string CLEAR_SCREEN = "\033[2J\033[1;1H";
    
   
    cout<<"   Wilkommen bei Minesweeper!"<<endl;
    cout<<"_______________________________"<<endl<<endl;        // Interface
    



    
    char Spielfeld[9][9];
    char Logik[9][9];



    
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {       //Spielfeld einstellen
            Spielfeld[i][j] = '#';
        }
    }
   
    
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {           //Logik einstellen
            Logik[i][j] = '0';
        }
    }
    for (int i = 1; i < 9; i++) {
        Spielfeld[0][i] = 'a' + (i - 1);        //Spalten einstellen
        Logik[0][i]     = 'a' + (i - 1);
    }
    
    for (int i = 0; i < 9; i++) {
        Spielfeld[i][0] = '0' + i;              //Zeilen einstellen
        Logik[i][0]     = '0' + i;
    }


    
    
    for (int i = 0; i < 9; i++)
    {
        cout<<"\t";
        for (int j = 0; j < 9; j++)     //Spielfeld ausgeben
        {
            cout<<Spielfeld[i][j];
        }
        cout<<endl;
    }

    cout<<endl;

    random_device rd;
    mt19937 gen(rd()); 
    uniform_int_distribution <> distrib(1, 8);   // Zufällige Zahl generieren für die Minen

    ////////////

    for (int i = 0; i < 10; i++)
    {
        int minex = distrib(gen);
        int miney = distrib(gen);
        
        if (Logik[minex][miney] == '*'){

            i--;
            continue;                           //Fals 2 mal das gleiche Zahl generiert wird, nohmal generieren.
        }
       
        

        Logik[minex][miney] = '*';              //Mine platzieren 

        for (int i = -1; i <= 1; i++)
        {
            for (int j = -1; j <= 1; j++)
            {
                int nachbar_x = minex + i;
                int nachbar_y = miney + j;
                if (nachbar_x >=1 && nachbar_x <= 8 && nachbar_y >= 1 && nachbar_y <= 8)    // Corner-Cases prüfen
                {
                    if (Logik[nachbar_x][nachbar_y] != '*')
                    {
                        Logik[nachbar_x][nachbar_y] += 1;
                    }    
                }
            }
        }
    }

    for (int i = 0; i < 9; i++)
    {
        cout<<"\t";
        for (int j = 0; j < 9; j++)
        {
            cout<<Logik[i][j];              // Logik ausgeben (Für Hilfe). Kann auskommentiert werden
        }
        cout<<endl;
    }

    cout<<endl;

    int minex;
    int miney;
    
   
    string eingabe;


    int zeile;
    int spalte;
    int Ziel = 54;
    int Zielzähler = 0;   

    while (true)
    {
        cout<<"Geben Sie bitte ein(z.B. a5). :";
        cin>>eingabe;
        spalte = eingabe[0] - 'a' + 1;  // Eingabe in Zahl umwandeln umwandeln
        zeile = eingabe[1] - '0';
        
        if(eingabe.length() != 2){

            cout<<"Bitte geben Sie eine Eingabe ein, die aus einem Buchstabe(a-h) und einer Zahl(1-8) besteht"<<endl<<endl;
            continue;                                   // Prüfen, ob die Eingabelänge passt
        }
        else if (spalte < 1 || spalte  > 8 || zeile < 1 || zeile > 8 )
        {
            cout<<"Ungültige Eingabe! Die Eingabe muss so aussehen: z.B. a4, b6, g8."<<endl<<endl;
            continue;                   // Prüfen, ob die Eingabe gültig ist.
        }
        
        
        cout<< CLEAR_SCREEN;

        if (Spielfeld[zeile][spalte] != '#')
        {
            cout<<"Sie haben das Feld schon aufgedeckt! Bitte geben Sie ein neues Feld auf!"<<endl<<endl;
            Spielfeldausgabe(Spielfeld);
            cout<<endl;                                     // Prüfen ob der Platz schon abgedeckt ist.
            Logikausgabe(Logik);
            continue;
        }else if (Logik[zeile][spalte] == '*')          // Prüfen, ob eine Miene gewählt wird.
        {
            cout<<CLEAR_SCREEN;
            cout<<"####-Sie haben verloren!-####"<<endl<<endl;
            Logikausgabe(Logik);
            cout<<endl<<"Letzte Eingabe:"<<eingabe<<endl;
            //Logikausgabe(Logik);
            
            return 0;

        } else{
            Spielfeld[zeile][spalte] = Logik[zeile][spalte];
            Zielzähler++;
            Spielfeldausgabe(Spielfeld);                            //Logik bei der gültigen Eingabe
            cout<<endl;
            Logikausgabe(Logik);
        
            cout<<"Letzte Eingabe:"<<eingabe<<endl<<endl;
        
            if(Zielzähler == Ziel){
            cout<<CLEAR_SCREEN;

            cout<<"Sie haben das Spiel gewonnen!"<<endl<<endl;
            Spielfeldausgabe(Spielfeld);
            cout<<endl<<"Letzte Eingabe:"<<eingabe<<endl;
            return 0;
        }

    }

    }
    return 0;
}

/*
Projektarbeit 2 – Minesweeper

Ihsan Egeli

Ich stimme der Veröffentlichung meines Source Code mit Namensnennung zu.

Copyright (C) 2025 Ihsan Egeli
SPDX-License-Identifier: MIT
*/