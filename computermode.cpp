#include <iostream>
#include <windows.h>
#include<iomanip>
#include<cmath>
#include<cstdlib>
#include<fstream>
#include <string> 
using namespace std;
struct LeaderboardEntry {
    string name;
    int    score;
    string result;
};



const int  MAX_ENTRIES       = 10;
const char LEADERBOARD_FILE[] = "leaderboard.txt";

int loadLeaderboard(LeaderboardEntry entries[MAX_ENTRIES])
{
    ifstream fin(LEADERBOARD_FILE);
    int count = 0;
    if (!fin.is_open()) return 0;
    while (count < MAX_ENTRIES &&
           fin >> entries[count].name >> entries[count].score >> entries[count].result)
        count++;
    fin.close();
    return count;
}

void saveLeaderboard(LeaderboardEntry entries[MAX_ENTRIES], int count)
{
    ofstream fout(LEADERBOARD_FILE);
    for (int i = 0; i < count; i++)
        fout << entries[i].name << " "
             << entries[i].score << " "
             << entries[i].result <<endl;
    fout.close();
}

void sortLeaderboard(LeaderboardEntry entries[MAX_ENTRIES], int count)
{
    for (int i = 0; i < count - 1; i++)
        for (int j = 0; j < count - i - 1; j++)
            if (entries[j].score < entries[j+1].score)
            {
                LeaderboardEntry tmp = entries[j];
                entries[j]          = entries[j+1];
                entries[j+1]        = tmp;
            }
}

void addLeaderboardEntry(string name, int score, string result)
{
    LeaderboardEntry entries[MAX_ENTRIES];
    int count = loadLeaderboard(entries);
    if (count < MAX_ENTRIES)
    {
        entries[count].name   = name;
        entries[count].score  = score;
        entries[count].result = result;
        count++;
    }
    else
    {
        sortLeaderboard(entries, count);
        if (score > entries[MAX_ENTRIES-1].score)
        {
            entries[MAX_ENTRIES-1].name   = name;
            entries[MAX_ENTRIES-1].score  = score;
            entries[MAX_ENTRIES-1].result = result;
        }
    }
    sortLeaderboard(entries, count);
    saveLeaderboard(entries, count);
}

void displayLeaderboard()
{
    LeaderboardEntry entries[MAX_ENTRIES];
    int count = loadLeaderboard(entries);

    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 14);
    cout << "============================================"<< endl;
    cout << "           BATTLESHIP LEADERBOARD            "<< endl;
    cout << "============================================"<< endl;
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);

    if (count == 0)
    {
        cout << "No entries yet. Play a game to get on the board!" << endl;
    }
    else
    {
        sortLeaderboard(entries, count);
        cout << "  " << left
             << setw(6)  << "RANK"
             << setw(20) << "NAME"
             << setw(10) << "SCORE"
             << setw(8)  << "RESULT" << endl;
        cout << "  --------------------------------------------" << endl;
        for (int i = 0; i < count; i++)
        {
            if      (i == 0) SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 14); // gold
            else if (i == 1) SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 8);  // silver
            else if (i == 2) SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 6);  // bronze
            else             SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
            cout << "  " << left
                 << setw(6)  << (i+1)
                 << setw(20) << entries[i].name
                 << setw(10) << entries[i].score
                 << setw(8)  << entries[i].result << endl;
        }
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
    }
    cout << "  ============================================\n" << endl;
}
int ships_num=5;
void setColor(int textColor, int bgColor)
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), bgColor * 16 + textColor);
}
void printBoard(char board[10][10],bool hideShips,int color);
int segmentsship(char baord[10][10]);
void clear();

void printgrid(char playerBoard[10][10], char playerattackRecord[10][10],char computerattackRecord[10][10] ,int p1Color, int coColor);

void initializeboard(char board[10][10])
{   
	for(int i=0;i<10;i++)
	{
		for(int j=0;j<10;j++)
		{
			board[i][j]='~';
		}
	}
	
}


void ship_placementplayer1(char playerboard[10][10],string ship_name[5],int ship_size[5],int colour)
{    
    int choice4;                                                       //vertical or horizontal
    bool hideShips=false;
    
    cout<<"Placement of ships of player 1"<<endl;
	for(int i=0;i<5;i++)
	{   
	int column;
    int row;
    int overlap;
   
    //validations of ships
    bool validplacement=false;
    while(validplacement==false)
    {   
	cout<<"Enter column number: ";
    cin>>column;
   
    cout<<"Enter row number: ";
    cin>>row;
    
     if (column<0||column>9||row<0||row>9) 
	    {
            cout << "ERROR! Coordinates must be between 0 and 9. Try again." << endl;
            continue; 
        }
        if(column+ship_size[i]>10)             //column validation
        {
		cout<<"ERROR!Enter row and column again"<<endl;
    	continue;
        }
        overlap=0;
        for(int j=0;j<5;j++)
        {
        	if(playerboard[row][column+j]=='S')
        	{
        		overlap=1;
        		break;
			}
		}
		if (overlap == 1) 
        {
            cout << "overlapping" << endl;
            continue; 
        }
        
        	validplacement=true;   	
}
    
        //valid placement	
    	if(ship_name[i]=="Aircraft Carrier"||ship_name[i]=="BattleShip"||ship_name[i]=="Destroyer"||ship_name[i]=="Submarine"||ship_name[i]=="Patrol Boat") 
		{   
		    cout<<"Setting up "<<ship_name[i]<<endl;
		    
			
		    if(ship_size[i]==5)
		    {
			   
			for(int j=0;j<5;j++)
			{
			    playerboard[row][column+j]='S';
			    
			    
		    }
		    printBoard(playerboard,hideShips,colour);
		    cout<<"Do you want vertical placement (1.Yes ,2.No)"<<endl;
			cin>>choice4;
			    if(choice4==1)
			    { 
			     bool validvertical=false;
    while(validvertical==false)
    {   
        if(row+ship_size[i]>10)             //column validation
        {
		cout<<"ERROR!This can't be vertically placed '"<<endl;
        break;
        }
        overlap=0;
        for(int k=0;k<ship_size[i];k++)
        {   
          
        	if (playerboard[row][column] == 'S'&& (row+k != row || column != column+k)) 
			{ 
			   if(playerboard[row+k][column]=='S')
			   {
			   
              overlap = 1; 
            break; 
            }
		}
	}
	if(overlap==1)
	{
		cout<<"Overlapping"<<endl;
		break;
	}
        else
        
        {
			for(int j=0; j<5; j++) {
            playerboard[row][column+j] = '~'; 
        }
				  for(int k=0;k<5;k++)
				  
			    	playerboard[row+k][column]='S';
			    	
				
	    
				printBoard(playerboard,hideShips,colour);
				validvertical=true;
			}
   }
		    
                }
            }
		    //size 4
		    else if(ship_size[i]==4)
		    {
			
			
			for(int j=0;j<4;j++)
			{
			    playerboard[row][column+j]='S';
			    
		    }
		    printBoard(playerboard,hideShips,colour);
		    cout<<"Do you want vertical placement (1.Yes ,2.No)"<<endl;
			cin>>choice4;
			    if(choice4==1)
			    
			{ 
			    bool validvertical=false;
    while(validvertical==false)
    {   
        if(row+ship_size[i]>10)             //column validation
        {
		cout<<"ERROR!This can't be vertically placed '"<<endl;
        break;
        }
        overlap=0;
        for(int k=0;k<ship_size[i];i++)
        {
        	if(playerboard[row+k][column]=='S')
        	{   
        	    overlap=1;
        		break;
			}
		}
		if(overlap==1)
	{
		cout<<"Overlapping"<<endl;
		break;
	}
		
        else
        {
		
				for(int j=0; j<4; j++) {
            playerboard[row][column+j] = '~'; 
        }
				  for(int k=0;k<4;k++)
			    	playerboard[row+k][column]='S';
			    	
				
				printBoard(playerboard,hideShips,colour);
		        validvertical=true;	
		}
	}
}
}

		
		
		    else if(ship_size[i]==3)
		    {
			
			for(int j=0;j<3;j++)
			{
			    playerboard[row][column+j]='S';
			    
		    }
		    printBoard(playerboard,hideShips,colour);
		    cout<<"Do you want vertical placement (1.Yes ,2.No)"<<endl;
			cin>>choice4;
			    if(choice4==1)
			    
			    { 
			     bool validvertical=false;
    while(validvertical==false)
    {   
        if(row+ship_size[i]>10)             //column validation
        {
		cout<<"ERROR!This can't be vertically placed '"<<endl;
        break;
        }
         overlap=0;
        for(int k=0;k<ship_size[i];k++)
        {
        	if(playerboard[row+k][column]=='S')
        	{   
        	    overlap=1;
        		break;
			}
		}
		if(overlap==1)
	{
		cout<<"Overlapping"<<endl;
		break;
	}
        else
        {
		
				for(int j=0; j<3; j++) {
            playerboard[row][column+j] = '~'; 
        }
				  for(int k=0;k<3;k++)
			    	playerboard[row+k][column]='S';
			    	
				
				printBoard(playerboard,hideShips,colour);
		validvertical=true;	
		}
	}
				for(int j=0; j<3; j++) {
            playerboard[row][column+j] = '~'; 
        }
				  for(int k=0;k<3;k++)
			    	playerboard[row+k][column]='S';
			    	
				}
				printBoard(playerboard,hideShips,colour);
			
	        }  
	        else if(ship_size[i]==2)
		    {
			
			for(int j=0;j<2;j++)
			{
			    playerboard[row][column+j]='S';
			    
		    }
		    printBoard(playerboard,hideShips,colour);
		    cout<<"Do you want vertical placement (1.Yes ,2.No)"<<endl;
			cin>>choice4;
			    if(choice4==1)
			    
			    { 
			     bool validvertical=false;
    while(validvertical==false)
    {   
        if(row+ship_size[i]>10)             //column validation
        {
		cout<<"ERROR!This can't be vertically placed '"<<endl;
        break;
        }
         overlap=0;
        for(int k=0;k<ship_size[i];i++)
        {
        	if(playerboard[row+k][column]=='S')
        	{   
        	    overlap=1;
        		break;
			}
		}
		if(overlap==1)
	{
		cout<<"Overlapping"<<endl;
		break;
	}
        else
        {
		
				for(int j=0; j<2; j++) {
            playerboard[row][column+j] = '~'; 
        }
				  for(int k=0;k<2;k++)
			    	playerboard[row+k][column]='S';
			    	
				
				printBoard(playerboard,hideShips,colour);
		validvertical=true;	
		}
	}
				for(int j=0; j<2; j++) {
            playerboard[row][column+j] = '~'; 
        }
				  for(int k=0;k<2;k++)
			    	playerboard[row+k][column]='S';
			    	
				}
				printBoard(playerboard,hideShips,colour);
            }
            
    }

  }
}

//random placing ship computer
void randplacement(char randboard[10][10], string player2, bool hideShips,
                   string ship_name[5], int ship_size[5], int colour)
{
    initializeboard(randboard);
    srand(time(0));
    hideShips = true;

    cout << "Placement of ships of " << player2 << endl;

    for (int i = 0; i < 5; i++)
    {
        int colum, row, choice4;
        bool validplacement = false;

        while (!validplacement)
        {
            int overlap = 0;          // reset overlap at the START of every attempt

            colum   = rand() % 10;
            row     = rand() % 10;
            choice4 = rand() % 2 + 1;

            if (choice4 == 1)         // vertical
            {
                if (row + ship_size[i] > 10) continue;

                for (int k = 0; k < ship_size[i]; k++)
                {
                    if (randboard[row + k][colum] == 'S')
                    {
                        overlap = 1;
                        break;
                    }
                }
            }
            else                      // horizontal
            {
                if (colum + ship_size[i] > 10) continue;

                for (int j = 0; j < ship_size[i]; j++)
                {
                    if (randboard[row][colum + j] == 'S')
                    {
                        overlap = 1;
                        break;
                    }
                }
            }

            if (overlap == 1) continue;   // bad position, try again

            // overlap == 0: place the ship
            if (choice4 == 1)
            {
                for (int k = 0; k < ship_size[i]; k++)
                    randboard[row + k][colum] = 'S';
            }
            else
            {
                for (int j = 0; j < ship_size[i]; j++)
                    randboard[row][colum + j] = 'S';
            }

            printBoard(randboard, hideShips, colour);
            validplacement = true;    // only set true after a clean placement
        }
    }
}
bool wincheck(char board[10][10])
{
	for(int i=0;i<10;i++)
	{
		for(int j=0;j<10;j++)
		{
		  if(board[i][j]=='S')
		  {
		  	return false;
		  }	
		}
	}
	return true;
}
void clearscreen() {
    #ifdef _WIN32
        
        system("cls");
    #else
        
        system("clear");
    #endif
}
void compattack(char playerboard[10][10],char attackrec[10][10],int &player2score)
{
	int row,colm;
	int validattack=0;
	
	while(validattack==0)
	{
	row=rand()%(9-0+1)+0;
	colm=rand()%(9-0+1)+0;
	if(playerboard[row][colm]=='S')
	{
		playerboard[row][colm]='X';
		attackrec[row][colm]='X';
		player2score+=10;
		validattack=1;
	}
	else if(playerboard[row][colm]=='~')
	{
		playerboard[row][colm]='O';
		attackrec[row][colm]='O';
		player2score-=1;
		if(player2score<0)
		player2score=0;
		validattack=1;
	}
	else if(playerboard[row][colm]=='O'||playerboard[row][colm]=='X')
	{
		cout<<"This cell is already attacked"<<endl;
		validattack=1;
	}
    }
    
}
void playerattack(char player2board[10][10],char attackr[10][10],int &player1score)
{
	int rows,colums;

	bool validattack=false;
	
    while(validattack==0)
	{
		cout<<"Enter row and column to attack on opponent : ";
	cin>>rows;
	cin>>colums;
	if((rows<0||rows>9)||(colums<0||colums>9))
	{
		cout<<"Turn wasted!"<<endl;
	}
	else if(player2board[rows][colums]=='S')
	{   
		player2board[rows][colums]='X';
		attackr[rows][colums]='X';
		player1score+=10;
		validattack=true;
	}
		else if(player2board[rows][colums]=='~')
	{   
		player2board[rows][colums]='O';
		attackr[rows][colums]='O';
		player1score-=1;
		if(player1score<0)
		player1score=0;
		validattack=true;
	}
	
	else if(player2board[rows][colums]=='X'||player2board[rows][colums]=='O')
	{
		cout<<"This cell is already attacked "<<endl;
		
	}

	
   }
	
}
void vscomputer(char playerboard[10][10], char randomboard[10][10], string player1name,string player2name, int co_color, int p1color)
{
    char playerattackrecord[10][10];
    char computerattackrecord[10][10];
    initializeboard(playerattackrecord);
    initializeboard(computerattackrecord);

    int player1score = 0;
    int player2score = 0;

    while (wincheck(playerboard) == false && wincheck(randomboard) == false)
    {
        //PLAYER TURN
        cout << "Player 1 turn" << endl;
        int segment = segmentsship(randomboard);   
        int ships = 0;
        if      (segment > 15) ships = 5;
        else if (segment > 12) ships = 4;
        else if (segment > 9)  ships = 3;
        else if (segment > 5)  ships = 2;
        else if (segment > 0)  ships = 1;

        int maxplashots = ships + 1;
if (maxplashots > 3) maxplashots = 3;
       for (int playershot = 0; playershot < maxplashots; playershot++)
{
    if (wincheck(randomboard)) break;
    cout << "Shot " << playershot + 1 << " of " << maxplashots << endl;
    printgrid(playerboard, playerattackrecord, computerattackrecord, p1color, co_color);

    playerattack(randomboard, playerattackrecord, player1score);
    printgrid(playerboard, playerattackrecord, computerattackrecord, p1color, co_color);

    cout << "Score -> Player: " << player1score << endl;
}

        if (wincheck(randomboard))
        {
        	printgrid(playerboard, playerattackrecord, computerattackrecord, p1color, co_color);

            cout << "Player 1 wins!" << endl;
            cout << "Player 1 score: " <<"score: "<< player1score << endl;
             addLeaderboardEntry(player1name, player1score, "WIN");  
            addLeaderboardEntry("Computer", player2score, "LOSS"); 
            displayLeaderboard();  
            break;
        }

        //COMPUTER TURN
        cout << "Computer's turn" << endl;
        segment = segmentsship(playerboard);      
        ships = 0;
        if      (segment > 15) ships = 5;
        else if (segment > 12) ships = 4;
        else if (segment > 9)  ships = 3;
        else if (segment > 5)  ships = 2;
        else if (segment > 0)  ships = 1;

        int maxcompshots = ships + 1;             
        if (maxcompshots > 3) maxcompshots = 3; 

        for (int computershots = 0; computershots < maxcompshots; computershots++)
        {
            if (wincheck(playerboard)) break;
            compattack(playerboard, computerattackrecord, player2score);
        }

        if (wincheck(playerboard))
        {
printgrid(playerboard, playerattackrecord, computerattackrecord, p1color, co_color);

            cout << "Computer wins!" << endl;
            cout << "Computer score: " << player2score << endl;
              addLeaderboardEntry(player1name, player1score, "LOSS");  
            addLeaderboardEntry("Computer", player2score, "WIN"); 
            displayLeaderboard();  
            break;
        }
printgrid(playerboard, playerattackrecord, computerattackrecord, p1color, co_color);

    }
}

    
	

void printgrid(char playerBoard[10][10], char playerattackRecord[10][10], char computerattackRecord[10][10], int p1Color, int coColor)
{   
    char cell;
	cout << "  ENEMY BOARD" << setw(40) << " " << "ENEMY GRID" << setw(25) << " " 
         << "PLAYER BOARD" << endl;
    cout<<"0 1 2 3 4 5 6 7 8 9"<<setw(16)<<" "<<"0    1     2     3     4     5     6     7     8     9  "<<setw(30)<<"0 1 2 3 4 5 6 7 8 9 "<<endl;
    cout<<"----------------------"<<setw(5)<<" "<<"--------------------------------------------------------------"<<setw(30)<<"-----------------------"<<endl;
    for(int i=0;i<10;i++)
    {   
        cout<<i<<" ";
    	for(int j=0;j<10;j++)
    	{    
    		char cell=playerattackRecord[i][j];
    		if(cell=='X'||cell=='O')
    		{
    			cout<<cell<<" ";
    			
			}
			
			else
			{
				cout<<". ";
			}
		}
		
	
	cout<<setw(10)<<i<<" ";
	for(int j=0;j<10;j++)
    	{
    		 
        
        char cell =playerattackRecord[i][j];
       
        if(cell=='~')
        {   
		    setColor(7, 1);
        	cout<<"  ~  ";
        	setColor(7, 0);
        	cout<<"¦";
		}
		else if(cell=='O')
		{   
		    setColor(0, 8);
			cout<<"  O  ";
			setColor(7, 0);
			cout<<"¦";
		}
		else if(cell=='X')
		{   
		    setColor(15, 12);
			cout<<"  X  ";
			setColor(7, 0);
			cout<<"¦";
		}
		}
	cout<<setw(5)<<i<<" ";
	for(int j=0;j<10;j++)
    	{
    		char cell=computerattackRecord[i][j];
    		if(cell=='S')
    		{
    			cout<<"S";
			}
    		else if(cell=='X'||cell=='O')
    		{
    			cout<<cell<<" ";
    			
			}
			else if(cell=='~')
			{
				cout<<". ";
			}
		}
		cout<<endl;
        	
}
cout<<endl;
cout<<"----------------------------------------"<<endl;
}

void printBoard(char board[10][10],bool hideShips,int color)
{ 
     
  
 cout << "     0    1    2    3    4    5    6    7    8    9  " << endl;
 cout << "    +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+" << endl;
     
    for (int i = 0; i < 10; i++)
    {   
        cout<<i<<" "<<"¦";
         for(int j=0;j<10;j++)
        {
        
        char cell = board[i][j];
       
        if(cell=='~')
        {   
		    setColor(7, 1);
        	cout<<"  ~  ";
        	setColor(7, 0);
        	cout<<"¦";
		}
		else if(cell=='O')
		{   
		    setColor(0, 8);
			cout<<"  O  ";
			setColor(7, 0);
			cout<<"¦";
		}
		else if(cell=='X')
		{   
		    setColor(15, 12);
			cout<<"  X  ";
			setColor(7, 0);
			cout<<"¦";
		}
		else if(cell=='S')      
		{    
		    if (hideShips == true)
		    {
			
			setColor(7,1);
			cout<<"  ~ ";
			setColor(7,0);
			cout<<"¦";
		    }
		    else
		    {
		    	setColor(0,color);
			cout<<"  S  ";
			setColor(7,0);
			cout<<"¦";
			}
			
		    
		}
        
	    
	    }
	    cout << endl;
        cout << "    +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----¦" << endl;
    }
   
    
}
int segmentsship(char board[10][10])
{                                                   //S count to decrease turns
	
	int count=0;
	for(int i=0;i<10;i++)
	{
		for(int j=0;j<10;j++)
		{
			if(board[i][j]=='S')
			{
			
			count++;
		}
		}
	}
	return count;
}


int main()
{    
    
    char playerboard[10][10];
    char player2board[10][10];
    char randomboard[10][10];
    int p1color;     //player1 ship color
    int p2color;        //player 2 ship color
    int co_color;       //computer ship color
    string player1name;
    string player2name;
    int choice2;          //either computer or player 2
    int choice;           //menu
    int choice1;           //color
    string ships[5]={"Aircraft Carrier","BattleShip","Destroyer","Submarine","Patrol Boat"}; //ships
    int ship[5]={5,4,3,3,2};                //sizes of ships 
    
	bool hideShips=false;
    srand(time(0));
     initializeboard(playerboard);
     setColor(7,0);        
    cout<<"------------------------------------------------------------------"<<endl;
    setColor(14,0);
	cout<<"                     WELCOME TO BATTLESHIP GAME           "<<endl<<"------------------------------------------------------------------"<<endl;
	setColor(15,0);
	setColor(14,0);
    cout<<setw(35)<<"Main MENU"<<endl;
    setColor(15,0);
	cout<<"------------------------------------------------------------------"<<endl;
    setColor(6,0);
    while(true)
    {
	
    cout<<"1.Start New Game "<<endl<<"2.Instructions"<<endl<<"3.View Leaderboard"<<endl<<"4.Exit"<<endl;
    //menu choice
    setColor(15,0);
    cin>>choice;
    if(choice==1)
 {
    	cout<<"START NEW GAME "<<endl<<"Enter player1 name: "<<endl;
		cin>>player1name;            
	//ship color choice
    cout<<"Enter you colour choice "<<endl<<"1.Light Green"<<endl<<"2.Bright White"<<endl<<"3.baby blue"<<endl;              //color ships
    cin>>choice1;
    
    if(choice1==1)              //change krna hay upper jaa ke
    {
    	p1color=10;                       //player 1 ship color
    
    	
	}
	else if(choice1==2)
    {
    	p1color=15;                       //player 1 ship color
    
    	
	}
	else if(choice1==3)
    {
    	p1color=11;                       //player 1 ship color
    
    	
	}
	cout<<"Player 1 initial board"<<endl;
	printBoard(playerboard,hideShips,p1color);     //p1 initial board
	cout<<"Select Mode "<<endl<<"1.Player "<<endl<<"2.Computer "<<endl;
	cin>>choice2;                  //mode selection
	
	if(choice2==1)
 {
		cout<<"Enter name of 2 player"<<endl;
		cin>>player2name;
		cout<<"Enter you colour choice "<<endl<<"1.Light Green"<<endl<<"2.Bright White"<<endl<<"3.Baby blue"<<endl;              //color ships
        cin>>choice1;
    
        if(choice1==1)              //change krna hay upper jaa ke
    {
    	
    	p2color=10;                     //player 2 ship color
        
    	
	}
	else if(choice1==2)
    {
    	
    	p2color=15;                     //player 2 ship color
       
    	
	}
	else if(choice1==3)
    {
    
    	p2color=11;                     //player 2 ship color
      
    	
	}
	cout<<"Initial board of player2"<<endl;             //player 2 initial board
	printBoard(playerboard,hideShips,p2color);
		
 }
 else if(choice2==2)
 {
 	player2name="computer";
 	choice1=rand()%(3-1+1)+1;
    if(choice1==1)              //change krna hay upper jaa ke
    {

        co_color=10;                   //computer random ship color
    	
	}
	else if(choice1==2)
    {
    	
        co_color=15;                  //computer random ship color
    	
	}
	else if(choice1==3)
    {
    
        co_color=11;                   //computer random ship color
    	
	}
	cout<<"Initial board of computer"<<endl;                  //computer initial board
	printBoard(playerboard,hideShips,p2color);
	
 	
 }

 ship_placementplayer1(playerboard,ships,ship,p1color);
 if(choice2==2)
 {
  
  randplacement(randomboard,player2name,hideShips,ships,ship,co_color);
  vscomputer(playerboard, randomboard, player1name, player2name, co_color, p1color);

 }
 
 }
 
 if(choice==2)
 {  
 setColor(14,0);
 
 cout<<"INSTRUCTIONS"<<endl;
 setColor(15,0);
 setColor(2,0);
cout<<"1.Place your ships on the board"<<endl;
setColor(15,0);
setColor(11,0);
cout<<"2.You and the computer take turns firing shots."<<endl;
setColor(15,0);
setColor(4,0);
cout<<"3.'O' means MISS, 'X' means HIT."<<endl;
setColor(15,0);
setColor(13,0);
cout<<"4.Sink all enemy ships to win!"<<endl;
setColor(15,0);


}
if(choice==3)
{
    displayLeaderboard();   
}
setColor(12,0);
if(choice==4)
{
    cout << "GAME OVER!" << endl;
    return -1 ;
}
setColor(15,0);
}
}
 
 
    





