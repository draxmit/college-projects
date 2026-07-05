#include<stdio.h>
#include<conio.h>
#include<windows.h>
#include<stdlib.h>
#include<unistd.h>
#include<time.h>
#include<ctype.h>

#define BLUE "\x1b[34m"
#define GREEN "\x1b[32m"
#define RED "\x1b[31m"
#define LIGHT_RED "\u001b[31;1m"
#define YELLOW "\u001b[38;5;229m"
#define RESETCOLOR "\x1b[0m"
#define BLACK "\x1b[30m"
#define CYAN "\x1b[38;2;96;211;211m"
#define LIGHT_BLUE "\x1b[38;2;55;112;237m"
#define HOF_BLUE "\x1b[38;2;59;120;255m"

typedef long long int ll;

typedef struct user
{
	char name[100];
	char password[100];
	ll highscore;
	user *prev, *next;
	user *seqnext;
} user;

int option = 1;
int pause = 0;

user *head[36], *tail[36];
user *headofseq = NULL, *tailofseq = NULL;
int counter = 0;
long long int currscore = 0;
int moves = 15;
 
int map[6][6] = {
				{0, 0, 0, 0, 0, 0},
				{0, 0, 0, 0, 0, 0},
				{0, 0, 0, 0, 0, 0},
				{0, 0, 0, 0, 0, 0},
				{0, 0, 0, 0, 0, 0},
				{0, 0, 0, 0, 0, 0}
				};
				
int map2[6][6] = {
				{0, 0, 0, 0, 0, 0},
				{0, 0, 0, 0, 0, 0},
				{0, 0, 0, 0, 0, 0},
				{0, 0, 0, 0, 0, 0},
				{0, 0, 0, 0, 0, 0},
				{0, 0, 0, 0, 0, 0}
				};

// FUNCTION DECLARATION 
void break3straight();
void break4straight();
void break5straight();
void breakbomb();
void clearallstreak();
void drop();
void exitgame();
void filetohashtable();
void fill(int map2[][6]);
void fillGravity(int x, int y, int flag);
user* generate(char* name, char* password, ll highscore);
void halloffame();
ll hashAlphNumName(char* name);
char* hashpassword(char* password);
int hasPattern(int map1[][6]);
void homePagelogged(user* activeuser);
void homePageunlogged();
void initializemap();
void insertbyName(char* name, char* password, ll highscore);
void inserttofile(char* username, char* password, ll highscore);
int isvalidmove(int map1[][6]);
void login(int isfail);
user* lookupbyname(char* name);
void mapexit(user* activeuser);
void merge(user** arr, ll l, ll m, ll r);
void mergeSort(user** arr, ll l, ll m, ll r);
void pausegame(user* activeuser, int x, int y, int flag);
void play(user* activeuser, int x, int y);	
void printmap(int x, int y);
void randomizemap();
void regist();
char* scanesc(char* username, int FLAGpw);
void swap(user* activeuser, int x, int y);
void updatescore(long long int currscore, user* activeuser);

// Check if there are uncrushed pattern in the map
int hasPattern(int map1[][6])
{
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 6; j++) {
        	if(!map1[i][j]) continue;
            if (j < 4
			&& map1[i][j] == map1[i][j + 1] 
			&& map1[i][j] == map1[i][j + 2]) {
                return 1; 
            }
            if (i < 4
			&& map1[i][j] == map1[i + 1][j] 
			&& map1[i][j] == map1[i + 2][j]) {
                return 1; 
            }
        }
    }
    return 0;
}

//Drop floating candies
void drop()
{
	for(int j = 0; j < 6; j++){
		for(int i = 5; i >= 0; i--){
			if(map[i][j] == 0){
				for(int k = i - 1; k >= 0; k--){
					if(map[k][j] != 0) {
						map[i][j] ^= map[k][j];
						map[k][j] ^= map[i][j];
						map[i][j] ^= map[k][j];
						break;
					}
				}
			}
		}
	}
}

//Generate valid candies for the empty tiles after all patterns are crushed
void fill(int map2[][6])
{
	srand(time(NULL) * getpid());
	for(int i = 0; i < 6; i++){
		for(int j = 0; j < 6; j++) {
			if(map2[i][j] == 0) {
				map2[i][j] =rand() % 4 + 1;
			}
		}
	}
	
	if(!isvalidmove) fill(map2);
}

//Checks if there exists a valid swap
int isvalidmove(int map1[][6])
{
	for(int i = 0; i < 5; i++){
		for(int j = 0; j < 5; j++){
			map1[i][j] ^= map1[i][j + 1];
			map1[i][j + 1] ^= map1[i][j];
			map1[i][j] ^= map1[i][j + 1];
			if(hasPattern(map)){
				map1[i][j] ^= map1[i][j + 1];
				map1[i][j + 1] ^= map1[i][j];
				map1[i][j] ^= map1[i][j + 1];
				return 1;
			}
			map1[i][j] ^= map1[i][j + 1];
			map1[i][j + 1] ^= map1[i][j];
			map1[i][j] ^= map1[i][j + 1];
			
			map1[i][j] ^= map1[i + 1][j];
			map1[i + 1][j] ^= map1[i][j];
			map1[i][j] ^= map1[i + 1][j];
			if(hasPattern(map)){
				map1[i][j] ^= map1[i + 1][j];
				map1[i + 1][j] ^= map1[i][j];
				map1[i][j] ^= map1[i + 1][j];
				return 1;
			}
			map1[i][j] ^= map1[i + 1][j];
			map1[i + 1][j] ^= map1[i][j];
			map1[i][j] ^= map1[i + 1][j];
		}
	}
	return 0;
}

//Fills the generated valid candies to the map
void fillGravity(int x, int y, int flag)
{
	drop();
	if(!flag)printmap(x, y);
	if(!flag) Sleep(200);	
	
	int tempmap[6][6];
	int temp2map[6][6];
	for(int i = 0; i < 6; i++){
		for(int j = 0; j < 6; j++){
			tempmap[i][j] = map[i][j];
			temp2map[i][j] = map[i][j];
		}
	}
	
	
	fill(tempmap);
	
	int sizefill[6] = {0};
	for(int j = 0; j < 6; j++){
		for(int i = 0; i < 6; i++){
			if(map[i][j] != tempmap[i][j]) sizefill[j]++;
		}
	}
	
	int max = sizefill[0];
	for(int j = 0; j < 6; j++){
		max = (sizefill[j] >= max)? sizefill[j] : max;
	}
	
	for(int k = 0; k < max; k++){
		for(int i = k; i >= 0; i--){
			for(int j = 0; j < 6; j++) {
				if(temp2map[i][j] != tempmap[i][j] &&  k < sizefill[j]){
					map[i][j] = tempmap[sizefill[j] - 1 - k + i][j];
				}
			}
		}
		if(!flag)printmap(x, y);	
		if(!flag) Sleep(225);
	}
}

//Break straight five patterns
void break5straight()
{
	for(int i = 0; i < 6; i++){
		for(int j = 0; j< 6; j++){
			if(!map[i][j]) continue;
			if( j + 4 < 6
			&& map[i][j] == map[i][j + 1] 
			&& map[i][j + 1] == map[i][j + 2]
			&& map[i][j + 2] == map[i][j + 3]
			&& map[i][j + 3] == map[i][j + 4]){
				currscore += 500;
				moves += 3;
				map[i][j] = 0;
				map[i][j + 1] = 0;
				map[i][j + 2] = 0;
				map[i][j + 3] = 0;
				map[i][j + 4] = 0;
			}
		}
	}
	
	for(int i = 0; i < 6; i++){
		for(int j = 0; j < 6; j++){
			if(!map[i][j]) continue;
			if(i + 4 < 6
			&& map[i][j] == map[i + 1][j] 
			&& map[i + 1][j] == map[i + 2][j]
			&& map[i + 2][j] == map[i + 3][j]
			&& map[i + 3][j] == map[i + 4][j]){
				currscore += 500;
				moves += 3;
				map[i][j] = 0;
				map[i + 1][j] = 0;
				map[i + 2][j] = 0;
				map[i + 3][j] = 0;
				map[i + 4][j] = 0;
			}
		}
	}
}

//Break bomb patterns
void breakbomb()
{
	for(int i = 0; i < 6; i++){
		for(int j = 0; j < 6; j++){
			if(!map[i][j]) continue;
			if(i - 2 >= 0 && j + 2 < 6
			&& map[i][j] == map[i - 1][j] 
			&& map[i - 1][j] == map[i - 2][j]
			&& map[i - 2][j] == map[i - 2][j + 1]
			&& map[i - 2][j + 1] == map[i - 2][j + 2]){
				currscore += 500;
				map[i][j] = 0;
				map[i - 1][j] = 0;
				map[i - 2][j] = 0;
				map[i - 2][j + 1] = 0;
				map[i - 2][j + 2] = 0;
				
				if(i-3 >= 0 && map[i - 3][j] != 0) {
					map[i - 3][j] = 0;
					currscore += 100;
				}
				if(i - 2 >= 0 && j - 1 >= 0 && map[i - 2][j - 1] != 0){
					map[i - 2][j - 1] = 0;
					currscore += 100;
				}
				if(i - 1 >= 0 && j + 1 < 6 && map[i - 1][j + 1] != 0){
					map[i - 1][j + 1] = 0;
					currscore += 100;
				}
				if(i - 3 >= 0 && j - 1 >= 0 && map[i - 3][j - 1] != 0){
					map[i - 3][j - 1] = 0;
					currscore += 100;
				}
				if(i - 3 >= 0 && j + 1 < 6 && map[i - 3][j + 1] != 0){
					map[i - 3][j + 1] = 0;
					currscore += 100;
				}
				if(i - 1 >= 0 && j - 1 >= 0 && map[i - 1][j - 1] != 0){
					map[i - 1][j - 1] = 0;
					currscore += 100;
				}
			}
		}
	}
	
	for(int i = 0; i < 6; i++){
		for(int j = 0; j < 6; j++){
			if(!map[i][j]) continue;
			if(i - 2 >= 0 && j - 2 >= 0
			&& map[i][j] == map[i - 1][j] 
			&& map[i - 1][j] == map[i - 2][j]
			&& map[i - 2][j] == map[i - 2][j - 1]
			&& map[i - 2][j - 1] == map[i - 2][j - 2]){
				currscore += 500;
				map[i][j] = 0;
				map[i - 1][j] = 0;
				map[i - 2][j] = 0;
				map[i - 2][j - 1] = 0;
				map[i - 2][j - 2] = 0;
				
				if(i-3 >= 0 && map[i - 3][j] != 0) {
					map[i - 3][j] = 0;
					currscore += 100;
				}
				if(i - 2 >= 0 && j + 1 < 6 && map[i - 2][j + 1] != 0){
					map[i - 2][j + 1] = 0;
					currscore += 100;
				}
				if(i - 1 >= 0 && j + 1 < 6 && map[i - 1][j + 1] != 0){
					map[i - 1][j + 1] = 0;
					currscore += 100;
				}
				if(i - 3 >= 0 && j - 1 >= 0 && map[i - 3][j - 1] != 0){
					map[i - 3][j - 1] = 0;
					currscore += 100;
				}
				if(i - 3 >= 0 && j + 1 < 6 && map[i - 3][j + 1] != 0){
					map[i - 3][j + 1] = 0;
					currscore += 100;
				}
				if(i - 1 >= 0 && j - 1 >= 0 && map[i - 1][j - 1] != 0){
					map[i - 1][j - 1] = 0;
					currscore += 100;
				}
			}
		}
	}
	
	for(int i = 0; i < 6; i++){
		for(int j = 0; j < 6; j++){
			if(!map[i][j]) continue;
			if(i + 2 < 6 && j + 2 < 6
			&& map[i][j] == map[i + 1][j] 
			&& map[i + 1][j] == map[i + 2][j]
			&& map[i + 2][j] == map[i + 2][j + 1]
			&& map[i + 2][j + 1] == map[i + 2][j + 2]){
				currscore += 500;
				map[i][j] = 0;
				map[i + 1][j] = 0;
				map[i + 2][j] = 0;
				map[i + 2][j + 1] = 0;
				map[i + 2][j + 2] = 0;
				
				if(i + 1 < 6 && j + 1 < 6 && map[i + 1][j + 1] != 0) {
					map[i + 1][j + 1] = 0;
					currscore += 100;
				}
				if(i + 1 < 6 && j - 1 >= 0 && map[i + 1][j - 1] != 0){
					map[i + 1][j - 1] = 0;
					currscore += 100;
				}
				if(i + 2 < 6 && j - 1 >= 0 && map[i + 2][j - 1] != 0){
					map[i + 2][j - 1] = 0;
					currscore += 100;
				}
				if(i + 3 < 6 && j - 1 >= 0 && map[i + 3][j - 1] != 0){
					map[i + 3][j - 1] = 0;
					currscore += 100;
				}
				if(i + 3 < 6 && map[i + 3][j] != 0){
					map[i + 3][j] = 0;
					currscore += 100;
				}
				if(i + 3 < 6 && j + 1 < 6 && map[i + 3][j + 1] != 0){
					map[i + 3][j + 1] = 0;
					currscore += 100;
				}
				
			}
		}
	}
	
	for(int i = 0; i < 6; i++){
		for(int j = 0; j < 6; j++){
			if(!map[i][j]) continue;
			if(i + 2 < 6 && j - 2 >= 0
			&& map[i][j] == map[i + 1][j] 
			&& map[i + 1][j] == map[i + 2][j]
			&& map[i + 2][j] == map[i + 2][j - 1]
			&& map[i + 2][j - 1] == map[i + 2][j - 2]){
				currscore += 500;
				map[i][j] = 0;
				map[i + 1][j] = 0;
				map[i + 2][j] = 0;
				map[i + 2][j - 1] = 0;
				map[i + 2][j - 2] = 0;
				
				if(i + 1 < 6 && j + 1 < 6 && map[i + 1][j + 1] != 0) {
					map[i + 1][j + 1] = 0;
					currscore += 100;
				}
				if(i + 1 < 6 && j - 1 >= 0 && map[i + 1][j - 1] != 0){
					map[i + 1][j - 1] = 0;
					currscore += 100;
				}
				if(i + 2 < 6 && j + 1 < 6 && map[i + 2][j + 1] != 0){
					map[i + 2][j + 1] = 0;
					currscore += 100;
				}
				if(i + 3 < 6 && j - 1 >= 0 && map[i + 3][j - 1] != 0){
					map[i + 3][j - 1] = 0;
					currscore += 100;
				}
				if(i + 3 < 6 && map[i + 3][j] != 0){
					map[i + 3][j] = 0;
					currscore += 100;
				}
				if(i + 3 < 6 && j + 1 < 6 && map[i + 3][j + 1] != 0){
					map[i + 3][j + 1] = 0;
					currscore += 100;
				}
			}
		}
	}
	
	//T PATTERN
	
	for(int i = 0; i < 6; i++){
		for(int j = 0; j < 6; j++){
			if(!map[i][j]) continue;
			if(i + 2 < 6 && j + 2 < 6
			&& map[i][j] == map[i][j  + 1] 
			&& map[i][j + 1] == map[i][j + 2]
			&& map[i][j + 1] == map[i + 1][j + 1]
			&& map[i + 1][j + 1] == map[i + 2][j + 1]){
				currscore += 500;
				map[i][j] = 0;
				map[i][j + 1] = 0;
				map[i][j + 2] = 0;
				map[i + 1][j + 1] = 0;
				map[i + 2][j + 1] = 0;
				
				if(i + 1 < 6 && map[i + 1][j] != 0) {
					map[i + 1][j] = 0;
					currscore += 100;
				}
				if(i - 1 >= 0 && map[i - 1][j] != 0){
					map[i - 1][j] = 0;
					currscore += 100;
				}
				if(i - 1 >= 0 && j + 1 < 6 && map[i - 1][j + 1] != 0){
					map[i - 1][j + 1] = 0;
					currscore += 100;
				}
				if(i - 1 >= 0 && j + 2 < 6 && map[i - 1][j + 2] != 0){
					map[i - 1][j + 2] = 0;
					currscore += 100;
				}
				if(i + 1 < 6 && j + 2 < 6 && map[i + 1][j + 2] != 0){
					map[i + 1][j + 2] = 0;
					currscore += 100;
				}
			}
		}
	}
	
	for(int i = 0; i < 6; i++){
		for(int j = 0; j < 6; j++){
			if(!map[i][j]) continue;
			if(i - 2 >= 0 && j + 2 < 6
			&& map[i][j] == map[i][j  + 1] 
			&& map[i][j + 1] == map[i][j + 2]
			&& map[i][j + 1] == map[i - 1][j + 1]
			&& map[i - 1][j + 1] == map[i - 2][j + 1]){
				currscore += 500;
				map[i][j] = 0;
				map[i][j + 1] = 0;
				map[i][j + 2] = 0;
				map[i - 1][j + 1] = 0;
				map[i - 2][j + 1] = 0;
				
				if(i - 1 >= 0 && j + 2 < 6 && map[i - 1][j + 2] != 0) {
					map[i - 1][j + 2] = 0;
					currscore += 100;
				}
				if(i - 1 >= 0 && map[i - 1][j] != 0){
					map[i - 1][j] = 0;
					currscore += 100;
				}
				if(i + 1 < 6 && map[i + 1][j] != 0){
					map[i + 1][j] = 0;
					currscore += 100;
				}
				if(i + 1 < 6 && j + 1 < 6 && map[i + 1][j + 1] != 0){
					map[i + 1][j + 1] = 0;
					currscore += 100;
				}
				if(i + 1 < 6 && j + 2 < 6 && map[i + 1][j + 2] != 0){
					map[i + 1][j + 2] = 0;
					currscore += 100;
				}
			}
		}
	}
	
	for(int i = 0; i < 6; i++){
		for(int j = 0; j < 6; j++){
			if(!map[i][j]) continue;
			if(i + 2 < 6 && j + 2 < 6
			&& map[i][j] == map[i + 1][j] 
			&& map[i + 1][j] == map[i + 2][j]
			&& map[i + 1][j] == map[i + 1][j + 1]
			&& map[i + 1][j + 1] == map[i + 1][j + 2]){
				currscore += 500;
				map[i][j] = 0;
				map[i + 1][j] = 0;
				map[i + 2][j] = 0;
				map[i + 1][j + 1] = 0;
				map[i + 1][j + 2] = 0;
				
				if(j + 1 < 6 && map[i][j + 1] != 0) {
					map[i][j + 1] = 0;
					currscore += 100;
				}
				if(i + 2 < 6 && j + 1 < 6 && map[i + 2][j + 1] != 0){
					map[i + 2][j + 1] = 0;
					currscore += 100;
				}
				if(j - 1 >= 0 && map[i][j - 1] != 0){
					map[i][j - 1] = 0;
					currscore += 100;
				}
				if(i + 1 < 6 && j - 1 >= 0 && map[i + 1][j - 1] != 0){
					map[i + 1][j - 1] = 0;
					currscore += 100;
				}
				if(i + 2 < 6 && j - 1 >= 0 && map[i + 2][j - 1] != 0){
					map[i + 2][j - 1] = 0;
					currscore += 100;
				}
				
				
			}
		}
	}
	
	for(int i = 0; i < 6; i++){
		for(int j = 0; j < 6; j++){
			if(!map[i][j]) continue;
			if(i + 2 < 6 && j - 2 >= 0
			&& map[i][j] == map[i + 1][j] 
			&& map[i + 1][j] == map[i + 2][j]
			&& map[i + 1][j] == map[i + 1][j - 1]
			&& map[i + 1][j - 1] == map[i + 1][j - 2]){
				currscore += 500;
				map[i][j] = 0;
				map[i + 1][j] = 0;
				map[i + 2][j] = 0;
				map[i + 1][j - 1] = 0;
				map[i + 1][j - 2] = 0;
				
				if(j + 1 < 6 && map[i][j + 1] != 0) {
					map[i][j + 1] = 0;
					currscore += 100;
				}
				if(i + 1 < 6 && j + 1 < 6 && map[i + 1][j + 1] != 0){
					map[i + 1][j + 1] = 0;
					currscore += 100;
				}
				if(i + 2 < 6 && j + 1 < 6 && map[i + 2][j + 1] != 0){
					map[i + 2][j + 1] = 0;
					currscore += 100;
				}
				if(j - 1 >= 0 && map[i][j - 1] != 0){
					map[i][j - 1] = 0;
					currscore += 100;
				}
				if(i + 2 < 6 && j - 1 >= 0 && map[i + 2][j - 1] != 0){
					map[i + 2][j - 1] = 0;
					currscore += 100;
				}
			}
		}
	}
}

//Break straight four patterns
void break4straight()
{
	for(int i = 0; i < 6; i++){
		for(int j = 0; j< 6; j++){
			if(!map[i][j]) continue;
			if(j + 3 < 6
			&& map[i][j] == map[i][j + 1] 
			&& map[i][j + 1] == map[i][j + 2]
			&& map[i][j + 2] == map[i][j + 3]){
				currscore += 400;
				moves += 1;
				map[i][j] = 0;
				map[i][j + 1] = 0;
				map[i][j + 2] = 0;
				map[i][j + 3] = 0;
			}
		}
	}
	
	for(int i = 0; i < 6; i++){
		for(int j = 0; j < 6; j++){
			if(!map[i][j]) continue;
			if(i + 3 < 6
			&& map[i][j] == map[i + 1][j] 
			&& map[i + 1][j] == map[i + 2][j]
			&& map[i + 2][j] == map[i + 3][j]){
				currscore += 400;
				moves += 1;
				map[i][j] = 0;
				map[i + 1][j] = 0;
				map[i + 2][j] = 0;
				map[i + 3][j] = 0;
			}
		}
	}
}

//Break straight three patterns
void break3straight()
{
	for(int i = 0; i < 6; i++){
		for(int j = 0; j< 6; j++){
			if(!map[i][j]) continue;
			if(j + 2 < 6
			&& map[i][j] == map[i][j + 1] 
			&& map[i][j + 1] == map[i][j + 2]){
				currscore += 300;
				map[i][j] = 0;
				map[i][j + 1] = 0;
				map[i][j + 2] = 0;
			}
		}
	}
	
	for(int i = 0; i < 6; i++){
		for(int j = 0; j < 6; j++){
			if(!map[i][j]) continue;
			if(i + 2 < 6
			&& map[i][j] == map[i + 1][j] 
			&& map[i + 1][j] == map[i + 2][j]){
				currscore += 400;
				map[i][j] = 0;
				map[i + 1][j] = 0;
				map[i + 2][j] = 0;
			}
		}
	}
}

//Break all patterns with priority (the priority is set by the sequence of the function calls)
void clearallstreak() 
{
	break5straight();
	breakbomb();
	break4straight();
	break3straight();
}

//Generate random candies
void randomizemap()
{
	srand(time(NULL) * getpid());
	for(int i = 0; i < 6; i++)
	{
		for(int j = 0; j < 6; j++)
		{
			map[i][j] = rand() % 4 + 1;
		}
	}
}

//Break all patterns and ensure valid swaps for the generated map
void initializemap()
{
	randomizemap();
	do
	{
		clearallstreak();
		fillGravity(0, 0, 1);
	}
	while(hasPattern(map) || !isvalidmove(map));
	currscore = 0;
	moves = 15;
}

//Print the current map
void printmap(int x, int y)
{
	system("cls");
	if(x < 0 || y < 0 || x > 5 || y > 5) return;
	for(int i = 0; i < 6; i++)
	{
		for(int j = 0; j < 6; j++)
		{
			if(map[i][j] == 0){
				if(i == x && j == y) printf("\x1b[0m:\x1b[32m[ ]\x1b[0m:");
				else if(i == x && j == y + 1) printf("\x1b[0m   ");
				else printf("\x1b[0m    ");
			}
			else if(i == x && j == y){
				printf("\x1b[0m:\x1b[32m[%d]\x1b[0m:\x1b[0", map[i][j]);
			}
			else if(i == x && j == y - 1){
				switch(map[i][j]) {
					case 1:
						printf("\u001b[31;1m"" [%d]""\x1b[0", map[i][j]);
						break;
					case 2:
						printf("\u001b[38;5;229m"" [%d]""\x1b[0", map[i][j]);
						break;
					case 3:
						printf("\x1b[38;2;55;112;237m"" [%d]""\x1b[0", map[i][j]);
						break;
					case 4:
						printf("\x1b[38;2;180;0;155m"" [%d]""\x1b[0", map[i][j]);
						break;
				}
			}
			else if(i == x && j == y + 1){
				switch(map[i][j]) {
					case 1:
						printf("\u001b[31;1m""[%d]""\x1b[0", map[i][j]);
						break;
					case 2:
						printf("\u001b[38;5;229m""[%d]""\x1b[0", map[i][j]);
						break;
					case 3:
						printf("\x1b[38;2;55;112;237m""[%d]""\x1b[0", map[i][j]);
						break;
					case 4:
						printf("\x1b[38;2;180;0;155m""[%d]""\x1b[0", map[i][j]);
						break;
				}
			}
			else {
				switch(map[i][j]) {
					case 1:
						printf("\u001b[31;1m"" [%d]\x1b[0", map[i][j]);
						break;
					case 2:
						printf("\u001b[38;5;229m"" [%d]\x1b[0", map[i][j]);
						break;
					case 3:
						printf("\x1b[38;2;55;112;237m"" [%d]\x1b[0", map[i][j]);
						break;
					case 4:
						printf("\x1b[38;2;180;0;155m"" [%d]\x1b[0", map[i][j]);
						break;
				}
			}
			
			if(j == 5) printf(" ");
		}
		printf("\n");
	}
	printf("\x1b[38;2;204;204;204m""Current score : \x1b[32m%-75d\n" RESETCOLOR, currscore);
	printf("\x1b[38;2;204;204;204m""Moves left    : \x1b[32m%-75d\n" RESETCOLOR, moves);
}

//Print the animation for gameplay exit
void mapexit(user* activeuser)
{
	system("cls");
	for(int k = 0; k < 6; k++){
		system("cls");
		for(int i = 0; i < 6; i++)
		{
			for(int j = 0; j < 6; j++)
				{
					if(i <= k && j <= k){
						printf(CYAN " [%d]""\x1b[0", map[i][j]);
					}
					else {
						switch(map[i][j]) {
						case 1:
							printf("\u001b[31;1m"" [%d]""\x1b[0", map[i][j]);
							break;
						case 2:
							printf("\u001b[38;5;229m"" [%d]""\x1b[0", map[i][j]);
							break;
						case 3:
							printf("\x1b[38;2;55;112;237m"" [%d]""\x1b[0", map[i][j]);
							break;
						case 4:
							printf("\x1b[38;2;180;0;155m"" [%d]""\x1b[0", map[i][j]);
							break;
					}	
					}
					
					if(j == 5) printf(" ");
				}
					printf("\n");
		}
		Sleep(100);
	}
}

//Pause game page
void pausegame(user* activeuser, int x, int y, int flag)
{
	int opt = 1;
	char mv;
	do{
		switch(opt){
			case 1:
				system("cls");
				puts("Game Paused");
				printf(GREEN"Resume Game          <<<\n"RESETCOLOR);
				printf("Quit Game (Progress will not be saved)\n");
				break;
			case 2:

				system("cls");
				puts("Game Paused");
				printf("Resume Game\n");
				printf(LIGHT_RED"Quit Game (Progress will not be saved) <<<\n"RESETCOLOR);
				break;	
		}
		mv = getch();
		switch(mv) {
			case 'w':
				opt = 1;
				break;
			case 's':
				opt = 2;
				break;
			default:
				break;
		}
	} while(mv != '\r');
	if(opt == 1) {
		if(flag == 1) play(activeuser, x, y);
		if(flag == 2) swap(activeuser, x, y);
	}
	else {
		mapexit(activeuser);
		homePagelogged(activeuser);	
	}
}

//The whole swap mechanism and animation
void swap(user* activeuser, int x, int y)
{
	int a = x, b = y;
	system("cls");
	char which;
	if(x < 0 || y < 0 || x > 5 || y > 5) return;
	for(int i = 0; i < 6; i++)
	{
		for(int j = 0; j < 6; j++)
		{
			if(map[i][j] == 0){
				if(i == x && j == y) printf("\x1b[0m     ");
				if(i == x && j == y + 1) printf("\x1b[0m   ");
				else printf("\x1b[0m    ");
			}
			else if(i == x && j == y){
				printf("\x1b[0m[\x1b[38;2;96;211;211m[%d]\x1b[0m]\x1b[0", map[i][j]);
			}
			else if(i == x && j == y - 1){
				switch(map[i][j]) {
					case 1:
						printf("\u001b[31;1m"" [%d]""\x1b[0", map[i][j]);
						break;
					case 2:
						printf("\u001b[38;5;229m"" [%d]""\x1b[0", map[i][j]);
						break;
					case 3:
						printf("\x1b[38;2;55;112;237m"" [%d]""\x1b[0", map[i][j]);
						break;
					case 4:
						printf("\x1b[38;2;180;0;155m"" [%d]""\x1b[0", map[i][j]);
						break;
				}
			}
			else if(i == x && j == y + 1){
				switch(map[i][j]) {
					case 1:
						printf("\u001b[31;1m""[%d]""\x1b[0", map[i][j]);
						break;
					case 2:
						printf("\u001b[38;5;229m""[%d]""\x1b[0", map[i][j]);
						break;
					case 3:
						printf("\x1b[38;2;55;112;237m""[%d]""\x1b[0", map[i][j]);
						break;
					case 4:
						printf("\x1b[38;2;180;0;155m""[%d]""\x1b[0", map[i][j]);
						break;
				}
			}
			else {
				switch(map[i][j]) {
					case 1:
						printf("\u001b[31;1m"" [%d]\x1b[0", map[i][j]);
						break;
					case 2:
						printf("\u001b[38;5;229m"" [%d]\x1b[0", map[i][j]);
						break;
					case 3:
						printf("\x1b[38;2;55;112;237m"" [%d]\x1b[0", map[i][j]);
						break;
					case 4:
						printf("\x1b[38;2;180;0;155m"" [%d]\x1b[0", map[i][j]);
						break;
				}
			}
			
			if(j == 5) printf(" ");
		}
		printf("\n");
	}
	printf("\x1b[38;2;204;204;204m""Current score : \x1b[32m%-75d\n" RESETCOLOR, currscore);
	printf("\x1b[38;2;204;204;204m""Moves left    : \x1b[32m%-75d\n" RESETCOLOR, moves);
	printf("Press 'e' to unlock, w a s d to select tiles, enter to swap");

	do
	{
		which = getch();
		if(which == '\r' && a == x && b == y) {
			play(activeuser, x, y);
			continue;
		}
		if(which == 27) {
			pausegame(activeuser, x, y, 2);
			continue;	
		}
		else if(which == 'a')
		{
			if(y - 1 < 0) continue;
			system("cls");
			for(int i = 0; i < 6; i++)
			{	
				for(int j = 0; j < 6; j++)
					{
						if(map[i][j] == 0){
							if(i == x && j == y) printf("\x1b[0m     ");				
							if(i == x && j == y + 1) printf("\x1b[0m   ");
							else printf("\x1b[0m    ");
						}
						else if(i == x && j == y){
							printf("\x1b[0m[\x1b[38;2;96;211;211m[%d]\x1b[0m]\x1b[0", map[i][j]);
						}
						else if(i == x && j == y - 1){
							printf("\x1b[0m:\x1b[32m[%d]\x1b[0m\x1b[0", map[i][j]);
						}
						else if(i == x && j == y + 1){
							switch(map[i][j]) {
								case 1:
									printf("\u001b[31;1m""[%d]""\x1b[0", map[i][j]);
									break;
								case 2:
									printf("\u001b[38;5;229m""[%d]""\x1b[0", map[i][j]);
									break;
								case 3:
									printf("\x1b[38;2;55;112;237m""[%d]""\x1b[0", map[i][j]);
									break;
								case 4:
									printf("\x1b[38;2;180;0;155m""[%d]""\x1b[0", map[i][j]);
									break;
							}
						}
						else {
							switch(map[i][j]) {
								case 1:
									printf("\u001b[31;1m"" [%d]\x1b[0", map[i][j]);
									break;
								case 2:
									printf("\u001b[38;5;229m"" [%d]\x1b[0", map[i][j]);
									break;
								case 3:
									printf("\x1b[38;2;55;112;237m"" [%d]\x1b[0", map[i][j]);
									break;
								case 4:
									printf("\x1b[38;2;180;0;155m"" [%d]\x1b[0", map[i][j]);
									break;
							}
						}
			
						if(j == 5) printf(" ");
					}
				printf("\n");
			}
			a = x;
			b = y - 1;		
		}
		
		else if(which == 'd')
		{
			if(y + 1 > 5) continue;
			system("cls");
			for(int i = 0; i < 6; i++)
			{	
				for(int j = 0; j < 6; j++)
					{
						if(map[i][j] == 0){
							if(i == x && j == y) printf("\x1b[0m     ");			
							if(i == x && j == y + 1) printf("\x1b[0m   ");
							else printf("\x1b[0m    ");
						}
						else if(i == x && j == y){
							printf("\x1b[0m[\x1b[38;2;96;211;211m[%d]\x1b[0m]\x1b[0", map[i][j]);
						}
						else if(i == x && j == y + 1){
							printf("\x1b[0m\x1b[32m[%d]\x1b[0m:\x1b[0", map[i][j]);
						}
						else if(i == x && j == y + 2){
							switch(map[i][j]) {
								case 1:
									printf("\u001b[31;1m""[%d]""\x1b[0", map[i][j]);
									break;
								case 2:
									printf("\u001b[38;5;229m""[%d]""\x1b[0", map[i][j]);
									break;
								case 3:
									printf("\x1b[38;2;55;112;237m""[%d]""\x1b[0", map[i][j]);
									break;
								case 4:
									printf("\x1b[38;2;180;0;155m""[%d]""\x1b[0", map[i][j]);
									break;
							}
						}
						else if(i == x && j == y - 1){
							switch(map[i][j]) {
								case 1:
									printf("\u001b[31;1m"" [%d]""\x1b[0", map[i][j]);
									break;
								case 2:
									printf("\u001b[38;5;229m"" [%d]""\x1b[0", map[i][j]);
									break;
								case 3:
									printf("\x1b[38;2;55;112;237m"" [%d]""\x1b[0", map[i][j]);
									break;
								case 4:
									printf("\x1b[38;2;180;0;155m"" [%d]""\x1b[0", map[i][j]);
									break;
							}
						}
						else {
							switch(map[i][j]) {
								case 1:
									printf("\u001b[31;1m"" [%d]\x1b[0", map[i][j]);
									break;
								case 2:
									printf("\u001b[38;5;229m"" [%d]\x1b[0", map[i][j]);
									break;
								case 3:
									printf("\x1b[38;2;55;112;237m"" [%d]\x1b[0", map[i][j]);
									break;
								case 4:
									printf("\x1b[38;2;180;0;155m"" [%d]\x1b[0", map[i][j]);
									break;
							}
						}
			
						if(j == 5) printf(" ");
					}
				printf("\n");
				}
				a = x;
				b = y + 1;
		}
		else if(which == 'w')
		{
			if(x - 1 < 0) continue;
			system("cls");
			for(int i = 0; i < 6; i++)
			{	
				for(int j = 0; j < 6; j++)
					{
						if(map[i][j] == 0){
							if(i == x && j == y) printf("\x1b[0m     ");
							if(i == x && j == y + 1) printf("\x1b[0m   ");
							else printf("\x1b[0m    ");
						}
						else if(i == x && j == y){
							printf("\x1b[0m[\x1b[38;2;96;211;211m[%d]\x1b[0m]\x1b[0", map[i][j]);
						}
						else if(i == x - 1 && j == y){
							printf("\x1b[0m:\x1b[32m[%d]\x1b[0m:\x1b[0", map[i][j]);
						}
						else if((i == x && j == y + 1)|| (i == x - 1 && j == y + 1)){
							switch(map[i][j]) {
								case 1:
									printf("\u001b[31;1m""[%d]""\x1b[0", map[i][j]);
									break;
								case 2:
									printf("\u001b[38;5;229m""[%d]""\x1b[0", map[i][j]);
									break;
								case 3:
									printf("\x1b[38;2;55;112;237m""[%d]""\x1b[0", map[i][j]);
									break;
								case 4:
									printf("\x1b[38;2;180;0;155m""[%d]""\x1b[0", map[i][j]);
									break;
							}
						}
						else {
							switch(map[i][j]) {
								case 1:
									printf("\u001b[31;1m"" [%d]\x1b[0", map[i][j]);
									break;
								case 2:
									printf("\u001b[38;5;229m"" [%d]\x1b[0", map[i][j]);
									break;
								case 3:
									printf("\x1b[38;2;55;112;237m"" [%d]\x1b[0", map[i][j]);
									break;
								case 4:
									printf("\x1b[38;2;180;0;155m"" [%d]\x1b[0", map[i][j]);
									break;
							}
						}
			
						if(j == 5) printf(" ");
					}
				printf("\n");
				}
				a = x - 1;
				b = y;
		}
		
		else if(which == 's')
		{
			if(x + 1 > 5) continue;
			system("cls");
			for(int i = 0; i < 6; i++)
			{	
			for(int j = 0; j < 6; j++)
				{
					if(map[i][j] == 0){
						if(i == x && j == y) printf("\x1b[0m     ");						
						if(i == x && j == y + 1) printf("\x1b[0m   ");
						else printf("\x1b[0m    ");
					}
					else if(i == x && j == y){
						printf("\x1b[0m[\x1b[38;2;96;211;211m[%d]\x1b[0m]\x1b[0", map[i][j]);
					}
					else if(i == x + 1 && j == y){
						printf("\x1b[0m:\x1b[32m[%d]\x1b[0m:\x1b[0", map[i][j]);
					}
					else if((i == x && j == y + 1)|| (i == x + 1 && j == y + 1)){
						switch(map[i][j]) {
							case 1:
								printf("\u001b[31;1m""[%d]""\x1b[0", map[i][j]);
								break;
							case 2:
								printf("\u001b[38;5;229m""[%d]""\x1b[0", map[i][j]);
								break;
							case 3:
								printf("\x1b[38;2;55;112;237m""[%d]""\x1b[0", map[i][j]);
								break;
							case 4:
								printf("\x1b[38;2;180;0;155m""[%d]""\x1b[0", map[i][j]);
								break;
						}
					}
					else {
						switch(map[i][j]) {
							case 1:
								printf("\u001b[31;1m"" [%d]\x1b[0", map[i][j]);
								break;
							case 2:
								printf("\u001b[38;5;229m"" [%d]\x1b[0", map[i][j]);
								break;
							case 3:
								printf("\x1b[38;2;55;112;237m"" [%d]\x1b[0", map[i][j]);
								break;
							case 4:
								printf("\x1b[38;2;180;0;155m"" [%d]\x1b[0", map[i][j]);
								break;
						}
					}
		
					if(j == 5) printf(" ");
				}
				printf("\n");
				}
				a = x + 1;
				b = y;
		}
		else if(which == 'e') play(activeuser, x, y);
		
		printf("\x1b[38;2;204;204;204m""Current score : \x1b[32m%-75d\n" RESETCOLOR, currscore);
		printf("\x1b[38;2;204;204;204m""Moves left    : \x1b[32m%-75d\n" RESETCOLOR, moves);
		printf("Press 'e' to unlock, w a s d to select tiles, enter to swap");
			
	} while(which != '\r');
	map[x][y] ^= map[a][b];
	map[a][b] ^= map[x][y];
	map[x][y] ^= map[a][b];
	if(!hasPattern(map)) {
		printmap(x, y);
		printf("Does not match\n");
		Sleep(750);
		map[x][y] ^= map[a][b];
		map[a][b] ^= map[x][y];
		map[x][y] ^= map[a][b];
		play(activeuser, a, b);
		Sleep(500);
		return;
	}
	moves -= 1;
	pause = 1;
	do{
		clearallstreak();
		printmap(x,y);
		Sleep(250);
		fillGravity(x, y, 0);
		Sleep(200);
	} while (hasPattern(map) || !isvalidmove);
	pause = 0;
	
	while (kbhit()) {
        getch();
    }
}

//Update the active user score after finished playing
void updatescore(long long int currscore, user* activeuser)
{
	FILE* data = fopen("users.txt", "w");
	
	
	user* temp = headofseq;
	while(temp){
		fprintf(data, "%s#%s#%lld\n", temp->name, temp->password, temp->highscore);
		temp = temp->seqnext;
	}
	fclose(data);
}

//The whole gameplay
void play(user* activeuser, int x, int y)
{
	char move;
	do
	{
		do
		{
			printmap(x, y);
			if(kbhit) {
				if(pause == 0) move = getch();;
			}
			switch(move) {
				case 'a':
					y--;
					if(y < 0) y++;
					break;
				case 'd':
					y++;
					if(y > 5) y--;
					break;
				case 's':
					x++;
					if(x > 5) x--;
					break;
				case 'w':
					x--;
					if(x < 0) x++;
					break;
				case 27:
					pausegame(activeuser, x, y, 1);
					break;
				
		}
		} while(move != '\r');
		swap(activeuser, x, y);	
	} while(moves > 0);
	mapexit(activeuser);
	system("cls");
	if(activeuser->highscore > currscore) {
		printf(CYAN "GOOD JOB! You Achieved Score of %lld Points!\n", currscore);
		printf("You are %lld points off from your high score, %lld points\n", activeuser->highscore - currscore, activeuser->highscore);
		printf("Please press Enter to continue...");
		char nx;
		do{
			nx = getch();
		} while (nx != '\r');
		currscore = 0;
		moves = 15;
		homePagelogged(activeuser);
	}
	else if(activeuser->highscore < currscore) {
		printf(CYAN "GOOD JOB! You Achieved Score of %lld Points!\n", currscore);
		printf("You surpassed your last high score, which is %lld points\n", activeuser->highscore);
		printf("Please press Enter to continue...");
		char nx;
		do{
			nx = getch();
		} while (nx != '\r');
		activeuser->highscore = currscore;
		updatescore(currscore, activeuser);
		currscore = 0;
		moves = 15;
		homePagelogged(activeuser);
	}
	else{
		printf(CYAN "GOOD JOB! You Achieved Score of %lld Points!\n", currscore);
		printf("You reached your last high score, which is %lld points\n", activeuser->highscore);
		printf("Please press Enter to continue...");
		char nx;
		do{
			nx = getch();
		} while (nx != '\r');
		currscore = 0;
		moves = 15;
		homePagelogged(activeuser);
	}
}

//Merge the divided user data based on highscore
void merge(user** arr, ll l, ll m, ll r)
{
	ll lsize = m - l + 1;
	ll rsize = r - m;
	
	user* larr[lsize], *rarr[rsize];
	for(ll i = 0; i < lsize; i++){
		larr[i] = arr[l + i];
	}
	for(ll i = 0; i < rsize; i++){
		rarr[i] = arr[m + 1 + i];
	}
	
	ll lid = 0, rid = 0;
	while(lid < lsize && rid < rsize)
	{
		if(larr[lid]->highscore >= rarr[rid]->highscore)
		{
			arr[l + lid + rid] = larr[lid];
			lid++;
		}
		else
		{
			arr[l + lid + rid] = rarr[rid];
			rid++;
		}
	}
	
	while(lid < lsize) 
	{
		arr[l + lid + rid] = larr[lid];
		lid++;
	}
	
	while(rid < rsize) 
	{
		arr[l + lid + rid] = rarr[rid];
		rid++;
	}
}

//Sort the user's data based on highscore
void mergeSort(user** arr, ll l, ll r)
{
	if(l >= r) return;
	ll m = l + (r - l)/2;
	
	mergeSort(arr, l, m);
	mergeSort(arr, m + 1, r);
	
	merge(arr, l, m, r);
}

//Map the user's data based on name to the hashtable
ll hashAlphNumName(char* name)
{
	if('0' <= name[0] && name[0] <= '9') return name[0] - '0';
	if('A' <= name[0] && name[0] <= 'Z') return 10 + name[0] - 'A';
	if('a' <= name[0] && name[0] <= 'z') return 10 + name[0] - 'a';
}

//Create/allocate memory for the new user data
user* generate (char* name, char* password, ll highscore)
{
	user* newNode = (user*)malloc(sizeof(user));
	newNode->highscore = highscore;
	strcpy(newNode->name, name);
	strcpy(newNode->password, password);
	newNode->next = NULL;
	newNode->prev = NULL;
	newNode->seqnext = NULL;
	return newNode;
}

//Insert user data to the hashtable
void insertbyName (char* name, char* password, ll highscore)
{
	counter++;
	ll index = hashAlphNumName(name);
	user* input = generate(name, password, highscore);
	
	if(!headofseq) {
		headofseq = tailofseq = input;
	}
	else {
		tailofseq->seqnext = input;
		tailofseq = input;
	}
	
	if(!head[index]) {
		head[index] = tail[index] = input;
		head[index]->next = NULL;
		head[index]->prev = NULL;
	}
	else{
		if(strcmp(head[index]->name, input->name) > 0) {
			head[index]->prev = input;
			input->next = head[index];
			head[index] = input;
			
		}
		else if(strcmp(tail[index]->name, input->name) < 0) {
			tail[index]->next = input;
			input->prev = tail[index];
			tail[index] = input;
			
		}
		else {
			user* temp = head[index];
			while(strcmp(temp->next->name, input->name) <= 0 && temp) {
				temp = temp->next;
			}
			input->prev = temp;
			input->next = temp->next;
			temp->next = input;
			input->next->prev = input;	
		}	
	}
}

//Hash the user's password
char* hashpassword(char* password)
{
	int index = 0;
	while(password[index] != '\0'){
		if(password[index] > 112) password[index] -= 16;
		else password[index] += 10;
		index++;
	}
	return password;
}

//Insert user data to the data file
void inserttofile(char* username, char* password, ll highscore)
{
	FILE* data = fopen("users.txt", "a");
	
	fprintf(data, "%s#%s#%lld\n", username, password, highscore);
	
	fclose(data);
}

//Fetch user's data from the data file
void filetohashtable()
{
	FILE* data = fopen("users.txt", "r");
	char readname[100];
	char readpw[100];
	ll readhs;
	
	char line[300];
	char *temp;
	while(fgets(line, sizeof(line), data))
	{
		sscanf(line, "%[^#]#%[^#]#%lld", readname, readpw, &readhs);
		printf("%s %s %lld\n", readname, readpw, readhs);
		insertbyName(readname, readpw, readhs);
	}
	fclose(data);
}

//Lookup certain user by their name
user* lookupbyname(char* name)
{
	user* result = NULL;
	int index = hashAlphNumName(name);
	user* temp = head[index];
	while(temp) {
		if(!(strcmp(temp->name, name))) {
			result = temp;
			break;
		}
		temp = temp->next;
	}
	
//	if(!result) {
//		printf("No such user!\n");
//	}
	return result;
}

//Dynamic string input where esc means exit
char* scanesc(char* username, int FLAGpw)
{
	int status = 0;
	
	int namesize = 1;
	while(namesize <= 100) {
            char ch = _getch();
            if (ch == 27) 
			{
                return NULL;
            } 
			else if (ch == '\r') 
			{
                break;
            } 
			else if (ch == '\b') 
			{
                if (namesize > 1) {
                    namesize--;
                    printf("\b \b");
                }
                
            }
            else if (!isalnum(ch))
            {
            	continue;
			}
			else {
                username[namesize-1] = ch;
                if(FLAGpw) putchar('*');
                else putchar(ch);
				namesize++;
            }
    }
    username[namesize - 1] = '\0';
    
    return username;
}

//Login page
void login(int isfail)
{
	system("cls");
	
	char username[100];
	char password[100];
	
	printf("Please Fill In Your Credentials\n");
	printf("Input Your Username : ");
	printf("\nPassword : ");
	if(isfail == 0) printf("\n");
	if(isfail == 1) printf(RED "\nInvalid credential. Please try logging in again." RESETCOLOR);
	printf("\nPress esc to go back\n");
	printf("\033[2;23H");
	if(!scanesc(username, 0)) return;
	while(!username[0]) {
		printf(RED"\033[4;1HBoth fields must be filled.                     "RESETCOLOR);
		printf("\033[2;23H");
		if(!scanesc(username, 0)) return;
	}
	printf("\033[3;12H");
	if(!scanesc(password, 1)) return;
	while(!password[0]) {
		printf(RED"\033[4;1HBoth fields must be filled.                      "RESETCOLOR);
		printf("\033[3;12H");
		if(!scanesc(password, 1)) return;
	}
	
	strcpy(password, hashpassword(password));
	
	if(!lookupbyname(username) || (strcmp(lookupbyname(username)->password, password))) {
		login(1);	
	}
	else {
		homePagelogged(lookupbyname(username));
	}
}

//Register page
void regist(int flag) //Gausah bikin validasi username[0] harus angka
{
	system("cls");
	char username[100];
	char password[100];
	
	printf("Register New Account");
	printf("\nInput Your Username : ");
	printf("\nPassword : ");
	if(!flag) printf("\n");
	else if(flag == 1) printf(RED "\nUser already exists, please try another." RESETCOLOR);
	printf("\nPress esc to go back\n");
	printf("\033[2;23H");
	if(!scanesc(username, 0)) return;
	while(!username[0]) {
		printf(RED"\033[4;1HBoth fields must be filled.             "RESETCOLOR);
		printf("\033[2;23H");
		if(!scanesc(username, 0)) return;
	}
	printf("\033[3;12H");
	if(!scanesc(password, 1)) return;
	while(!password[0]) {
		printf(RED"\033[4;1HBoth fields must be filled.             "RESETCOLOR);
		printf("\033[3;12H");
		if(!scanesc(password, 1)) return;
	}
	
	if(lookupbyname(username)) regist(1);
	else{
		strcpy(password, hashpassword(password));
		inserttofile(username, password, 0);
		insertbyName(username, password, 0);
		printf(GREEN"\033[4;1HAccount successfully created. Please wait a moment."RESETCOLOR);
		Sleep(1000);
	}
	
}

//Hall Of Fame Page
void halloffame() //Lebar kolom 20 dan 10
{

	user* arr[counter];
	user* slider = headofseq;
	ll cntr = 0;
	char temp;
	if(!slider)
	{
	
		do
		{
			system("cls");
			printf(HOF_BLUE"%c%c%c%c%c%c%c%c%cXYtrus Leaderboard%c%c%c%c%c%c%c%c%c\n" RESETCOLOR,
			205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205);
			printf(CYAN"%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c\n" RESETCOLOR,
			201, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 203, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 187);
			printf(CYAN "%c ", 186);
			printf(RESETCOLOR "%-20s", "Username");
			printf(CYAN " %c ", 186);
			printf(RESETCOLOR "%-10s", "High Score");
			printf(CYAN " %c\n", 186);
			printf("%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c\n",
			204, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 202, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 185);
			printf(CYAN "%c ", 186);
			printf(RESETCOLOR "     No User Data Currently      ");
			printf(CYAN " %c\n", 186);
			printf("%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c" RESETCOLOR,
			200, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 188);
			printf("\n");
			printf("           Page 1 of 1             \n");
			printf("       Press Enter to exit");
			
			temp = getch();
		} while(temp != '\r');
	}
	else
	{
		while(slider) {
			arr[cntr] = slider;
			cntr++;
			slider = slider->seqnext;
		}

		mergeSort(arr, 0, counter - 1);
	
		ll page = 1;
		ll maxpage = (!(counter % 10))? counter/10 : (counter/10 + 1);
		
		do
		{
			system("cls");
			int amt2display = (page == maxpage)? ((counter % 10)? counter % 10 : 10 ): 10; 
			printf(HOF_BLUE"%c%c%c%c%c%c%c%c%cXYtrus Leaderboard%c%c%c%c%c%c%c%c%c\n" RESETCOLOR,
			205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205);
			printf(CYAN"%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c\n" RESETCOLOR,
			201, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 203, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 187);
			printf(CYAN "%c ", 186);
			printf(RESETCOLOR "%-20s", "Username");
			printf(CYAN " %c ", 186);
			printf(RESETCOLOR "%-10s", "High Score");
			printf(CYAN " %c\n", 186);
			printf("%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c\n",
			204, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 206, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 185);
			for(int i = 0; i < amt2display; i++) 
			{
				printf(CYAN "%c ", 186);
				printf(RESETCOLOR "%-20s", arr[10*(page - 1)+ i]->name);
				printf(CYAN " %c ", 186);
				if(arr[10*(page - 1) + i]->highscore) printf(RESETCOLOR "%-10lld", arr[10*(page - 1) + i]->highscore);
				else printf(RESETCOLOR "%-10s", "N/A");
				printf(CYAN " %c\n", 186);
			}
			printf("%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c" RESETCOLOR,
			200, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 202, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 188);
			printf("\n");
			if(maxpage == page && page == 1) {
				printf("           Page %lld of %lld              \n", 1, 1);
				printf("       Press Enter to exit");	
			}
			else if(page == 1) {
				printf("           Page %lld of %lld           D >\n", page, maxpage);
				printf("       Press Enter to exit");	
			}
			else if(page == maxpage) {
				printf("< A        Page %lld of %lld              \n", page, maxpage);
				printf("       Press Enter to exit");
			}
			else{
				printf("< A        Page %lld of %lld           D >\n", page, maxpage);
				printf("       Press Enter to exit");
			}
			
			temp = getch();
			if(temp == 'd' && page != maxpage) page++;
			if(temp == 'a' && page != 1) page--;
		} while(temp != '\r');
	}
	
}

//Exit program page
void exitgame()
{

	system("cls");
	char map[47][91] = {
		"@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@#SS%?***++++++++++***?%SS#@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@",
		"@@@@@@@@@@@@@@@@@@@@@@@@@@@#%?*+++**??%?+;;;;;;;+++++++++++*?%#@@@@@@@@@@@@@@@@@@@@@@@@@@@",
		"@@@@@@@@@@@@@@@@@@@@@@@#%*+++*?%S#####S;yy+*?%SSS#######S%?*+++*%#@@@@@@@@@@@@@@@@@@@@@@@ ",
		"@@@@@@@@@@@@@@@@@@@@@S?*+*?%S##########*:y?S###################S%?*++?S@@@@@@@@@@@@@@@@@@@",
		"@@@@@@@@@@@@@@@@@@S?+yy:+?%############**S##############%S#########S%*++?S@@@@@@@@@@@@@@@@",
		"@@@@@@@@@@@@@@@%*++*???**+*?%S####%S##S###############S%##SS#########S%*+*%@@@@@@@@@@@@@@@",
		"@@@@@@@@@@@@@%++*S#########SSSS###SS##################SSS?*#############S*++%@@@@@@@@@@@@@",
		"@@@@@@@@@@@%++?S#####################################S%?+*S###############S?++%@@@@@@@@@@@",
		"@@@@@@@@@S*;*S######################################%*;;?##S################S*;*S@@@@@@@@@",
		"@@@@@@@@?++%################yyy##################S?+;;+%#S%###################%++?@@@@@@@@",
		"@@@@@@#*;*#################################SS%?*+;;;*%##%%#####################S*;*#@@@@@@",
		"@@@@@S++%#SS##########k#############SS%?**++;;;;+*?S##%?%########################?++S@@@@@",
		"@@@@S+;yy*?S####k####kk#####SS%?**++;;;;;;;++*?%S##S%*+%##########################%++S@@@@",
		"@@@S+;;+%######kk###kkk#S%*++;;;;;;;;;++**?%SS##SSSSSSSS%##########################%++S@@@",
		"@@#*;+%########kkSkkS##?+;;;;;;;;;;++*?%SS##SSSSSSSS%##############################%++#@@@",
		"@@?;*#########Skyk%##S+;;;;;;:;;++*%SS#############S###########################S%kk%kk+?@@",
		"@S++S#########%yk?##S+;+;;;::;++?%SS##############################################S*k;++S@",
		"@*;?##########?yk###*;++;:::;++?%%S#################################################%k+*@ ",
		"S++S##########yy%##S+;+;::::+;*%S###########S%%?*******?%%?**?SS%S###################S+++S",
		"?+*###########%y%##%;++;::,:;;+S##########%*+;;;;;;;;;;;;;+*++;++%####################%;+?",
		"*;?###########Skk##S;++;::,:;++S%S####SSS*;++++++++;;;;;:::;;++;;+?####################*+*",
		"+;%############ykS##+;+;::,::;;+%??S##S#SSS%%%%%?????*+;;;:,,:;;;;;?##kS###############%++",
		"+;%#############Sk##?;;;;;:,,:;;+*???%%SS#########S%????+;;::,::;+;;%##kk##############%++",
		"+;%##############SS##?;;;;;;:,::;;;+***?????????S#S##S??%++;::,::;+;*##SkS#############%++",
		"*;?###################?+;;+++;;;;;;;;;;;;;;;;;+%#SS####SS%;+;:,::;+;+###kk#############?+*",
		"?++S###################?**++***++;;;;;;;;;++?%###########S++;:,::;+;+###kkS############*+?",
		"S+;*##################%%###S%?%SS%%%??%%%SS#############S%++;:::;++;*###kkS###########S++S",
		"@*+;y################################################SS%?*+;:::;;+;+S##%ykS#####yy+y##?+*@",
		"@S+;;yS######################yy######################S%?++;::;;;+;;*##SkykS#######;:*%++S@",
		"@@?++yyyS###########################SS#####SS#####S%?*++;;:;;;;;;+%#Skyyk?########?;+++?@@",
		"@@#*+++yyy%########################%%S%%%SS###S%%?*++;;;;;;;;;;+?S#kyy#ykk#########*;++#@@",
		"@@@S++%##########################S**?%SS##S%??*++;;;;;;;;++**?S###yk###yk#########*;++#@@@",
		"@@@@S++%########################S**%###S?*++;;;;;;++**?%%S##############k########S+++S@@@@",
		"@@@@@S+;?######################S?%##S?++;;;+**?%%S###############################*;+S@@@@@",
		"@@@@@@#*;*S###################S%#S?*;;;+?%S###############yyy##################S*;*#@@@@@@",
		"@@@@@@@?++%#################SS#S*;;*%########################################%++?@@@@@@@@@",
		"@@@@@@@@S*;*S#################%;+*%########################################S*;*S@@@@@@@@@@",
		"@@@@@@@@@@%++?S##############?+?%S###########################y##########S%*++%@@@@@@@@@@@@",
		"@@@@@@@@@@@@%++*S###########%?SS%S##################S########yy?yy++++*++;+%@@@@@@@@@@@@@@",
		"@@@@@@@@@@@@@@%*+*%S###########%%###################yy###########yy?*+;+*%@@@@@@@@@@@@@@@@",
		"@@@@@@@@@@@@@@@@@S?++*%S########SS##############S#####S###########y*++?S@@@@@@@@@@@@@@@@@@",
		"@@@@@@@@@@@@@@@@@@@@S?++*?%S##################S*+#############y?*++?S@@@@@@@@@@@@@@@@@@@@@",
		"@@@@@@@@@@@@@@@@@@@@@@@#%*+++*?%S#########S%?+::?########yy?*+++*%#@@@@@@@@@@@@@@@@@@@@@@@",
		"@@@@@@@@@@@@@@@@@@@@@@@@@@@@#%?*+++******+++;;;+?y%???**+++*?%#@@@@@@@@@@@@@@@@@@@@@@@@@@@",
		"@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@#SS%?***++++++++++***?%SS#@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@",
		"                      Relentlessly Move Forward and Achieve Our Dream                     ",
		"                                        24-1                                              "
	};
  
	for(int i = 0; i < 47; i++) {
		for (int j = 0; j < 90; j++){
			switch (map[i][j]) {
				case '@':
					printf(BLACK);
					printf("%c", map[i][j]);
					printf(RESETCOLOR);
					break;
				case 'k':
					printf(LIGHT_RED);
					printf("%c", map[i][j]);
					printf(RESETCOLOR);
					break;
				case 'y':
					printf(YELLOW);
					printf("%c", map[i][j]);
					printf(RESETCOLOR);
					break;
				case '#':
					printf(LIGHT_BLUE);
					printf("%c", map[i][j]);
					printf(RESETCOLOR);
					break;
				default:
					printf(CYAN);
					printf("%c", map[i][j]);
					printf(RESETCOLOR);
					break;
			}
			//Alternative smaller sleep function
			for(int i = 0; i < 400000; i++){
				int a;
			}
		}
		puts("");
	}
	exit(1);
}

//Home page for unlogged user
void homePageunlogged()
{
	char move;
	while(1)
	{
		do
		{
			system("cls");
			switch (option) {
			case 1:
				printf("Welcome to XYtrus!\n");
				printf(GREEN "Login                <<<\n" RESETCOLOR);
				printf("Register\n");
				printf("Hall of Fame\n");
				printf("Exit Game\n");
				printf(YELLOW "\nPress 'w' to move up and 's' to move down your choice. Press enter to go to the menu you chose.\n" RESETCOLOR);
				break;
			case 2:
				printf("Welcome to XYtrus!\n");
				printf("Login\n");
				printf(GREEN "Register             <<<\n" RESETCOLOR);
				printf("Hall of Fame\n");
				printf("Exit Game\n");
				printf(YELLOW "\nPress 'w' to move up and 's' to move down your choice. Press enter to go to the menu you chose.\n" RESETCOLOR);
				break;
			case 3:
				printf("Welcome to XYtrus!\n");
				printf("Login\n");
				printf("Register\n");
				printf(GREEN "Hall of Fame         <<<\n" RESETCOLOR);
				printf("Exit Game\n");
				printf(YELLOW "\nPress 'w' to move up and 's' to move down your choice. Press enter to go to the menu you chose.\n" RESETCOLOR);
				break;
			case 4:
				printf("Welcome to XYtrus!\n");
				printf("Login\n");
				printf("Register\n");
				printf("Hall of Fame\n");
				printf(GREEN "Exit Game            <<<\n" RESETCOLOR);
				printf(YELLOW "\nPress 'w' to move up and 's' to move down your choice. Press enter to go to the menu you chose.\n" RESETCOLOR);
				break;
			}
			move = getch();
			if(move == 'w') {
				if(option == 1) continue;
				else option--;
			}
			if(move == 's') {
				if(option == 4) continue;
				else option++;
			}
		} while(move != 13);
		
		switch (option) {
			case 1:
				login(0);
				break;
			case 2:
				regist(0);
				break;
			case 3:
				halloffame();
				break;
			case 4:
				exitgame();
				break;
		}
	}
}

//Home page for user who has logged in
void homePagelogged(user* activeuser)
{
	char move;
	while(1)
	{
		do
		{
			system("cls");
			switch (option) {
			case 1:
				printf("\x1b[38;2;204;204;204m""Welcome to XYtrus, \x1b[36m%s\x1b[0m!\n", activeuser->name);
				printf(GREEN "Play Game            <<<\n" RESETCOLOR);
				printf("Hall of Fame\n");
				printf("Log Out\n");
				printf("Exit Game\n");
				printf(YELLOW "\nPress 'w' to move up and 's' to move down your choice. Press enter to go to the menu you chose.\n" RESETCOLOR);
				break;
			case 2:
				printf("\x1b[38;2;204;204;204m""Welcome to XYtrus, \x1b[36m%s\x1b[0m!\n", activeuser->name);
				printf("Play Game\n");
				printf(GREEN "Hall of Fame         <<<\n" RESETCOLOR);
				printf("Log Out\n");
				printf("Exit Game\n");
				printf(YELLOW "\nPress 'w' to move up and 's' to move down your choice. Press enter to go to the menu you chose.\n" RESETCOLOR);
				break;
			case 3:
				printf("\x1b[38;2;204;204;204m""Welcome to XYtrus, \x1b[36m%s\x1b[0m!\n", activeuser->name);
				printf("Play Game\n");
				printf("Hall of Fame\n");
				printf(GREEN "Log Out              <<<\n" RESETCOLOR);
				printf("Exit Game\n");
				printf(YELLOW "\nPress 'w' to move up and 's' to move down your choice. Press enter to go to the menu you chose.\n" RESETCOLOR);
				break;
			case 4:
				printf("\x1b[38;2;204;204;204m""Welcome to XYtrus, \x1b[36m%s\x1b[0m!\n", activeuser->name);
				printf("Play Game\n");
				printf("Hall of Fame\n");
				printf("Log Out\n");
				printf(GREEN "Exit Game            <<<\n" RESETCOLOR);
				printf(YELLOW "\nPress 'w' to move up and 's' to move down your choice. Press enter to go to the menu you chose.\n" RESETCOLOR);
				break;
			}
			move = getch();
			if(move == 'w') {
				if(option == 1) continue;
				else option--;
			}
			if(move == 's') {
				if(option == 4) continue;
				else option++;
			}
		} while(move != 13);
		
		switch (option) {
			case 1:
				initializemap();
				while (kbhit()) {
        			getch();
    			}
				play(activeuser, 0, 0);
				printf("\x1b[0   ");
				break;
			case 2:
				halloffame();
				break;
			case 3:
				homePageunlogged();
				break;
			case 4:
				exitgame();
				break;
		}
	}
}

int main (){
	filetohashtable();
	printf("A");
	homePageunlogged();
	return 0;
}
