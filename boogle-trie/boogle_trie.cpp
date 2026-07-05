#include<stdio.h>
#include<stdlib.h>
#include<conio.h>
#include<string.h>
#include<windows.h>

#define RESET  "\x1b[0m"
#define RED    "\x1b[31m"
#define GREEN  "\x1b[92m"
#define YELLOW "\x1b[93m"
#define BLUE   "\x1b[94m"
#define FRAME  "\x1b[33m"
#define TEXTCOLOR   "\x1b[96m"

#define CHARACTER 62

typedef struct dictionary 
{
	char description[10000];
	int isEnd;
	dictionary* child[CHARACTER];	
} dictionary;

void printLogo()
{
	printf(FRAME" _____                                                                _____ \n");
    printf("( ___ )                                                              ( ___ )\n");
    printf(" |   |~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~|   | \n");
    printf(" |   |"GREEN "                                                                "                                 FRAME"|   | \n");
    printf(" |   | "GREEN"      d8b                                    "                    RED"d8b              "          FRAME" |   | \n");
    printf(" |   | "GREEN"      ?88                                    "                    RED"88P               "         FRAME"|   | \n");
    printf(" |   | "GREEN"       88b                                  "                      RED"d88                "       FRAME"|   | \n");
    printf(" |   | "GREEN"       888888b  "BLUE" d8888b  "YELLOW" d8888b  "GREEN" d888b8b "RED" 888   "YELLOW" d8888b      "FRAME"|   | \n");
    printf(" |   | "GREEN"       88P `?8b "BLUE"d8P' ?88 "YELLOW"d8P' ?88 "GREEN"d8P' ?88  "RED"?88   "YELLOW"d8b_,dP      "FRAME"|   | \n");
    printf(" |   | "GREEN"      d88,  d88 "BLUE"88b  d88 "YELLOW"88b  d88 "GREEN"88b  ,88b "RED" 88b  "YELLOW"88b          "FRAME"|   | \n");
    printf(" |   | "GREEN"     d88'`?88P' "BLUE"`?8888P' "YELLOW"`?8888P' "GREEN"`?88P'`88b "RED" 88b "YELLOW"`?888P'      "FRAME"|   | \n");
    printf(" |   | "GREEN"                                       "                 GREEN"  )88                   "          FRAME"|   | \n");
    printf(" |   | "GREEN"                                      "                 GREEN"  ,88P                   "          FRAME"|   | \n");
    printf(" |   |  "GREEN"                                   "                 GREEN"`?8888P                    "          FRAME"|   | \n");
    printf(" |   |  "GREEN"                                                             "                                   FRAME" |   | \n");
    printf(" |___|~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~|___| \n");
    printf("(_____)                                                              (_____) \n" RESET);
}

void clearscreen()
{
	system("cls");
	printLogo();
}

void pressEnterToContinue()
{
	printf(TEXTCOLOR"\nPress enter to continue...");
	char temp[1000]; scanf("%[^\n]", temp); getchar(); 
}

int getIndex(char character)
{
	int index;
	
	if( character >= 'a' && character <= 'z' ) index = 10 + 2*(character - 'a') + 1;
	else if ( character >= 'A' && character <= 'Z' )  index = 10 + 2*(character - 'A');
	else if ( character >= '0' && character <= '9' )  index = character - '0';
	
	return index;
}

int getCharacter(int index)
{
	char character;
	
	if( index >= 0 && index <= 9 ) character = index + '0';
	else if( index >= 10 && index <= 61 && index % 2 ) character = (index - 11)/2 + 'a';
	else if( index >= 10 && index <= 61 && !(index % 2) ) character = (index - 10)/2 + 'A';
	
	return character;
}

dictionary* createNode()
{
	dictionary* newNode = (dictionary*)malloc(sizeof(dictionary));
	
	newNode->isEnd = 0;
	for( int i = 0; i < CHARACTER; i++ ) newNode->child[i] = NULL;
	newNode->description[0] = '\0';
	
	return newNode;
}

void insert(dictionary* root, char* word, char* description)
{
	dictionary* current = root;
	int length = strlen(word);
	
	for( int i = 0; i < length; i++ )
	{
		int index = getIndex(word[i]);
		
		if( current->child[index] == NULL )	current->child[index] = createNode();
		
		current = current->child[index];
	}
	
	int isNew = 0;
	if(current->description[0] == '\0')	isNew = 1;
	
	if( !current->isEnd ) current->isEnd = 1;

	strcpy(current->description, description);

	if( isNew ) printf(GREEN"\nSuccessfully released new slang word."RESET);
	else printf(GREEN"\nSuccessfully updated a slang word."RESET);
}

dictionary* searchPrefix(dictionary* root, char* prefix, int length)
{
	for( int i = 0; i < length; i++ )
	{
		int index = getIndex(prefix[i]);
		
		if( !root->child[index] ) return NULL;
		
		root = root->child[index];
	}
	
	return root;
}

int print(dictionary* current, char* buffer, int depth, long long int count)
{
	if( current->isEnd ) 
	{
		buffer[depth] = '\0';
		printf("%lld. %s\n", count, buffer);
		count++;
	}
	
	for( int i = 0; i < CHARACTER; i++ )
	{
		if( current->child[i] )
		{
			buffer[depth] = getCharacter(i);
			count = print(current->child[i], buffer, depth + 1, count);	
		} 
	}
	
	return count;	
}

void releaseSlang(dictionary* root)
{
	clearscreen();
	printf("\n");
	
	char slang[100000];
	char description[100000];
	
	while(1)
	{
		printf(TEXTCOLOR"Input a new slang word [Must be more than 1 characters and contains no space]: "RESET);
		int inputted = scanf("%[^\n]", slang); getchar();
		
		int flagChar = 0;
		int flagSpace = 1;
		int flagNonAlphanumeric = 0;
		for( int i = 0; slang[i] != '\0'; i++ )
		{
			if( slang[i] == ' ' ) flagSpace = 0;
			if( !(('0' <= slang[i] && slang[i] <= '9') 
			   || ('a' <= slang[i] && slang[i] <= 'z') 
			   || ('A' <= slang[i] && slang[i] <= 'Z') 
			   || slang[i] == ' ') )
			{
				flagNonAlphanumeric = 1;
				break;
			}
			flagChar++;
		}
		
		if(inputted && flagChar > 1 && flagSpace && !flagNonAlphanumeric ) break;
		else if( flagNonAlphanumeric ) printf(RED"The slang must only contain alphanumeric characters : [a-z] or [A-Z] or [0-9]!\n"RESET);	
	}
	
	while(1)
	{
		printf(TEXTCOLOR"Input a new slang word description [Must be more than 2 words]: "RESET);
		int inputted = scanf("%[^\n]", description); getchar();
		
		int wordcount = 0;
		int wordstatus = 0;
		for( int i = 0; description[i] != '\0'; i++ )
		{
			if( !wordstatus && description[i] != ' ' ) {
				wordcount++;
				wordstatus = 1;
			}
			
			if( description[i] == ' ' ) wordstatus = 0;
		}
		
		if( inputted && wordcount > 2 ) break;
	}
	
	insert(root, slang, description);
	
	pressEnterToContinue();
}

void searchSlang(dictionary* root)
{
	clearscreen();
	printf("\n");
	
	char toSearch[10000];
	int flagChar;
	
	while(1)
	{
		printf(TEXTCOLOR"Input a slang word to be searched [Must be more than 1 characters and contains no space]: "RESET);
		scanf("%[^\n]", toSearch); getchar();
		
		flagChar = 0;
		int flagSpace = 1;
		int flagNonAlphanumeric = 0;
		for( int i = 0; toSearch[i] != '\0'; i++ )
		{
			if( toSearch[i] == ' ' ) flagSpace = 0;
			if( !(('0' <= toSearch[i] && toSearch[i] <= '9') 
			   || ('a' <= toSearch[i] && toSearch[i] <= 'z') 
			   || ('A' <= toSearch[i] && toSearch[i] <= 'Z') 
			   || toSearch[i] == ' ') )
			{
				flagNonAlphanumeric = 1;
				break;
			}
			flagChar++;
		}
		
		if( flagChar > 1 && flagSpace && !flagNonAlphanumeric ) break;
		else if( flagNonAlphanumeric ) printf(RED"The slang must only contain alphanumeric characters : [a-z] or [A-Z] or [0-9]!\n"RESET);	
	}
	
	printf("\n");
	
	dictionary* current = searchPrefix(root, toSearch, flagChar);
	
	if( !current || !current->isEnd )
	{
		printf(TEXTCOLOR"There is no word \"%s\" in the dictionary."RESET, toSearch);
		pressEnterToContinue();
	}
	else
	{
		printf(TEXTCOLOR"Slang word  : %s\n"RESET, toSearch);
		printf(TEXTCOLOR"Description : %s\n"RESET, current->description);
		pressEnterToContinue();
	}
}

void viewByPrefix(dictionary* root)
{
	clearscreen();
	printf("\n");
	
	int isEmpty = 1;
	for( int i = 0; i < CHARACTER; i++ ) if( root->child[i] ) isEmpty = 0;
	
	if( isEmpty ) 
	{
		printf(TEXTCOLOR"There is no slang word yet in the dictionary."RESET);
		pressEnterToContinue();
	}
	else
	{
		char prefix[10000];
		
		while(1)
		{
			printf(TEXTCOLOR"Input a prefix to be searched: "RESET);
			int inputted = scanf("%[^\n]", prefix); getchar();
			
			int flagNonAlphanumeric = 0;
			for( int i = 0; prefix[i] != '\0'; i++ )
			{
				if( !(('0' <= prefix[i] && prefix[i] <= '9') 
				   || ('a' <= prefix[i] && prefix[i] <= 'z') 
				   || ('A' <= prefix[i] && prefix[i] <= 'Z')) )
				{
					flagNonAlphanumeric = 1;
					break;
				}
			}
			
			if( inputted && !flagNonAlphanumeric ) break;
			if( !inputted ) printf(RED"Please enter a prefix!\n"RESET);
			else if ( flagNonAlphanumeric ) printf(RED"Prefix must contain only alphanumeric characters: [a-z] or [A-Z] or [0-9]!\n"RESET);
		}
		
		root = searchPrefix(root, prefix, strlen(prefix));
		
		if( !root ) 
		{
			printf(TEXTCOLOR"\nThere is no prefix \"%s\" in the dictionary."RESET, prefix);
			pressEnterToContinue();	
		}
		else
		{
			char buffer[10000];
			strcpy(buffer, prefix);
		
			printf(TEXTCOLOR"Words starts with \"%s\":\n", prefix);
			print(root, buffer, strlen(buffer), 1);
			printf(RESET);
			pressEnterToContinue();
		}
	}
}

void viewAll(dictionary* root) 
{
	clearscreen();
	printf("\n");
	char buffer[10000];
	
	int isEmpty = 1;
	for( int i = 0; i < CHARACTER; i++ ) if( root->child[i] ) isEmpty = 0;
	
	if( isEmpty )
	{
		printf(TEXTCOLOR"There is no slang word yet in the dictionary."RESET);
		pressEnterToContinue();
	}
	else 
	{
		printf(TEXTCOLOR"List of all slang words in the dictionary:\n");
		print(root, buffer, 0, 1);
		printf(RESET);
		pressEnterToContinue();
	}
}

void exitPage()
{
	clearscreen();
	printf(TEXTCOLOR"\nThank you... Have a nice day :)\n"RESET);
	exit(0);
}

void main_menu(dictionary* root) 
{
	int opt = 1;
	while(1)
	{
		clearscreen();
		
		while(1)
		{
			clearscreen();
			printf(TEXTCOLOR"                          Welcome to Boogle Slang!\n\n");
			printf(RESET);
			
			if(opt == 1) printf(GREEN"       1. Release a new slang word                                     <\n" RESET);
			else printf("       1. Release a new slang word\n");
			
			if(opt == 2) printf(GREEN"       2. Search a slang word                                          <\n" RESET);
			else printf("       2. Search a slang word\n");
			
			if(opt == 3) printf(GREEN"       3. View all slang words starting with a certain prefix word     <\n" RESET);
			else printf("       3. View all slang words starting with a certain prefix word\n");
			
			if(opt == 4) printf(GREEN"       4. View all slang words                                         <\n" RESET);
			else printf("       4. View all slang words\n");
			
			if(opt == 5) printf(GREEN"       5. Exit                                                         <\n" RESET);
			else printf("       5. Exit\n");
			
			printf(TEXTCOLOR"\n                   Press \"W\" or \"S\" to move your selection\n");
			printf(TEXTCOLOR"                          Press ENTER to select it");
			
			char key = getch();
			if( (key == 'W' || key == 'w') && opt > 1 ) opt--; 
			if( (key == 'S' || key == 's') && opt < 5 ) opt++; 
			if( key == '\r' ) break;
		}
		
		switch( opt ){
			case 1:
				releaseSlang(root);
				break;
			case 2:
				searchSlang(root);
				break;
			case 3:
				viewByPrefix(root);
				break;
			case 4:
				viewAll(root);
				break;
			case 5:
				exitPage();
				break;			
		}
	}
}

int main () 
{
	dictionary* root = createNode();
	main_menu(root);
	return 0;
}
