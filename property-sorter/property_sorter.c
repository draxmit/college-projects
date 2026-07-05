#include<stdio.h>
#include<windows.h> //For system("cls") function, responsible to clear the screen
#include<ctype.h> //For isdigit function
#include<stdlib.h> //For atoi function

typedef long long int ll; //Shorten the data type long long int to be ll

//Defining the struct datatype which will be the csv data storage
typedef struct Data {
	char Location_1[101];
	char Location_2[101];
	long long int Price;
	int Rooms;
	int Bathrooms;
	int CarParks;
	char Type[51];
	char Furnish[51];
}Data;

Data data[10000]; //Declaration of the array to store the data
Data sorted[10000]; //Declaration of the array that acts as the data clone to fasten the searching query
int size = 0;

//Check whether a string is convertible to integer (if it is a valid number)
int isNum(char* str){
	if(*str == '\0') return 0;
	
	if(*str == '+' || *str == '-') str++;
	
	int dec = 0;
	while(*str){
		if(*str == '.'){
			if(dec) return 0;
			dec == 1;
		}
		else if(!isdigit(*str)){
			return 0;
		}
		str++;
	}
	
	return 1;
}

//Taking the data from the csv and store it to the array of data declared before
void fetchFile(){
	FILE* csv = fopen("file(in).csv", "r");
	
	if(!csv) {
		printf("ERROR: file(in).csv not found!");
		return;	
	}
	
	int count = 0;
	int flagToSkipCSVTitle = 1;
	char test[100000];
	while(!feof(csv)){
		if(flagToSkipCSVTitle) {
			fscanf(csv, "%[^\n]\n", test);
			flagToSkipCSVTitle = 0;
			continue;
		}
		fscanf(csv, "%[^,],%[^,],%lld,%d,%d,%d,%[^,],%[^\n]\n", 
		data[count].Location_1, data[count].Location_2, &data[count].Price, 
		&data[count].Rooms, &data[count].Bathrooms, &data[count].CarParks,
		data[count].Type, data[count].Furnish);
		
		sorted[count].Price = data[count].Price;
		sorted[count].Rooms = data[count].Rooms;
		sorted[count].Bathrooms = data[count].Bathrooms;
		sorted[count].CarParks = data[count].CarParks;
		strcpy(sorted[count].Location_1, data[count].Location_1);
		strcpy(sorted[count].Location_2, data[count].Location_2);
		strcpy(sorted[count].Type, data[count].Type);
		strcpy(sorted[count].Furnish, data[count].Furnish);
		count++;
	}
	
	size = count;
}

//The required function that is responsible to display rows of data based on user input
void Display(long long int number_of_rows_to_be_displayed) {
	if(number_of_rows_to_be_displayed > size) number_of_rows_to_be_displayed = size;
	printf("\nLocation                  City              Price       Rooms Bathroom    Carpark     Type        Furnish");
	for(int i = 0; i < number_of_rows_to_be_displayed; i++){
			printf("\n%-26s%-18s%-12lld%-6d%-12d%-12d%-12s%s", 
			data[i].Location_1, data[i].Location_2, data[i].Price, 
			data[i].Rooms, data[i].Bathrooms, data[i].CarParks,
			data[i].Type, data[i].Furnish);
	}
}

//Menu for displaying the data
void display() {
	int first = 1;
	while(1){
		if(!first){
			system("cls");
			printf("What do you want to do?\n");
			printf("1. Display data\n");
			printf("2. Search data\n");
			printf("3. Sort data\n");
			printf("4. Export data\n");
			printf("5. Exit\n");
			printf("Your choice: 1\n");
		}
		long long int displaySize;
		while(1){
			printf("Number of rows: "); scanf("%lld", &displaySize); getchar();
			if(displaySize > 0) break;
			else printf("Please enter a positive number!!!\n");
		}
		
		Display(displaySize);
		
		char opt;
		while(1){
			printf("\n\nDo you want to display another data (Y/N, Y for yes, N to go back to main menu)? "); 
			scanf("%c", &opt); getchar();
			if(opt == 'Y' || opt == 'y' || opt == 'N' || opt == 'n') break;
		}
		
		if(opt == 'Y' || opt == 'y')
		{
			first = 0;
			continue;
		}
		else{
			return;
		}
	}
}

//Comparison function of location column to be used in searching and sorting
ll compLocation(Data a, Data b){
	return strcmpi(a.Location_1, b.Location_1);
}

//Comparison function of city column to be used in searching and sorting
ll compCity(Data a, Data b){
	return strcmpi(a.Location_2, b.Location_2);
}

//Comparison function of type column to be used in searching and sorting
ll compType(Data a, Data b){
	return strcmpi(a.Type, b.Type);
}


//Comparison function of furnish column to be used in searching and sorting
ll compFurnish(Data a, Data b){
	return strcmpi(a.Furnish, b.Furnish);
}


//Comparison function of price column to be used in searching and sorting
ll compPrice(Data a, Data b){
	return a.Price - b.Price;
}

//Comparison function of rooms column to be used in searching and sorting
ll compRooms(Data a, Data b){
	return a.Rooms - b.Rooms;
}

//Comparison function of bathroom column to be used in searching and sorting
ll compBathroom(Data a, Data b){
	return a.Bathrooms - b.Bathrooms;
}

//Comparison function of carpark column to be used in searching and sorting
ll compCarpark(Data a, Data b){
	return a.CarParks - b.CarParks;
}

//Function responsible to merge subarrays in merge sort
void merge(Data arr[], ll l, ll m, ll r, ll (*comp)(Data, Data), int flag)
{
	ll lsize = m - l + 1;
	ll rsize = r - m;
	
	Data larr[lsize], rarr[rsize];
	for(int i = 0; i < lsize; i++)
	{
		larr[i] = arr[l + i];
	}
	for(int i = 0; i < rsize; i++)
	{
		rarr[i] = arr[m + 1 + i];
	}
	
	ll lid = 0, rid = 0;
	while(lid < lsize && rid < rsize){
		ll compare = (flag)? comp(larr[lid], rarr[rid]) : comp(rarr[rid], larr[lid]);
		if(compare > 0){
			arr[l + lid + rid] = rarr[rid];
			rid++;
		}
		else{
			arr[l + lid + rid] = larr[lid];
			lid++;
		}
	}
	
	while(lid < lsize){
		arr[l + lid + rid] = larr[lid];
		lid++;
	}
	while(rid < rsize){
		arr[l + lid + rid] = rarr[rid];
		rid++;
	}
	
}

//Function responsible to divide and mergesort data 
void mergeSort(Data arr[], ll l, ll r, ll (*comp)(Data, Data), int flag)
{
	if(l >= r) return;
	
	ll m = l + (r - l)/2;
	
	mergeSort(arr, l, m, comp, flag);
	mergeSort(arr, m + 1, r, comp, flag);
	
	merge(arr, l, m, r, comp, flag);
}

//Function responsible to search the leftmost index of the targetted data based on column values
int bSearchString(Data arr[], ll left, ll right, Data target, ll (*comp)(Data, Data))
{
	if(left > right) return -1;
	ll mid = left + (right - left)/2;
	
	if(comp(arr[mid], target) == 0) {
		ll least = bSearchString(arr, left, mid - 1, target, comp);
		return (least == -1)? mid : least;	
	}
	else if(comp(arr[mid], target) > 0) return bSearchString(arr, left, mid - 1, target, comp);
	else return bSearchString(arr, mid + 1, right, target, comp);
}

//Function responsible to print all data on which value is searched
void print(Data sorted[], int index, ll (*comp)(Data, Data)){
	printf("Data found. Detail of data:\n");
	printf("Location                  City              Price       Rooms Bathroom    Carpark     Type        Furnish");			
	for(int i = index; i < size ; i++){
		if(comp(sorted[i], sorted[index]) == 0) {
			printf("\n%-26s%-18s%-12lld%-6d%-12d%-12d%-12s%s", 
			sorted[i].Location_1, sorted[i].Location_2, sorted[i].Price, 
			sorted[i].Rooms, sorted[i].Bathrooms, sorted[i].CarParks,
			sorted[i].Type, sorted[i].Furnish);
		}
	}	
}

//The required function to display all data that match the search query
void SelectRow(char* column, char* query_value) {
	if(stricmp(column, "Price") == 0){
			Data temp;
			temp.Price = atoi(query_value);
			mergeSort(sorted, 0, size - 1, compPrice, 1);
			int leftmost = bSearchString(sorted, 0, size - 1, temp, compPrice);
			if(leftmost != -1) print(sorted, leftmost, compPrice);
			else printf("Data not found!\n");
		}
		else if(stricmp(column, "Rooms") == 0){
			Data temp;
			temp.Rooms = atoi(query_value);
			mergeSort(sorted, 0, size - 1, compRooms, 1);
			int leftmost = bSearchString(sorted, 0, size - 1, temp, compRooms);
			if(leftmost != -1) print(sorted, leftmost, compRooms);
			else printf("Data not found!\n");
		}
		else if(stricmp(column, "Bathroom") == 0){
			Data temp;
			temp.Bathrooms = atoi(query_value);
			mergeSort(sorted, 0, size - 1, compBathroom, 1);
			int leftmost = bSearchString(sorted, 0, size - 1, temp, compBathroom);
			if(leftmost != -1) print(sorted, leftmost, compBathroom);
			else printf("Data not found!\n");
		}
		else if(stricmp(column, "Carpark") == 0){
			Data temp;
			temp.CarParks = atoi(query_value);
			mergeSort(sorted, 0, size - 1, compCarpark, 1);
			int leftmost = bSearchString(sorted, 0, size - 1, temp, compCarpark);
			if(leftmost != -1) print(sorted, leftmost, compCarpark);
			else printf("Data not found!\n");
		}
		else if(stricmp(column, "Location") == 0){
			Data temp;
			strcpy(temp.Location_1, query_value);
			mergeSort(sorted, 0, size - 1, compLocation, 1);
			int leftmost = bSearchString(sorted, 0, size - 1, temp, compLocation);
			if(leftmost != -1) print(sorted, leftmost, compLocation);
			else printf("Data not found!\n");
		}
		else if(stricmp(column, "City") == 0){
			Data temp;
			strcpy(temp.Location_2, query_value);
			mergeSort(sorted, 0, size - 1, compCity, 1);
			int leftmost = bSearchString(sorted, 0, size - 1, temp, compCity);
			if(leftmost != -1) print(sorted, leftmost, compCity);
			else printf("Data not found!\n");
		}
		else if(stricmp(column, "Type") == 0){
			Data temp;
			strcpy(temp.Type, query_value);
			printf("%lld\n", temp.Type);
			mergeSort(sorted, 0, size - 1, compType, 1);
			int leftmost = bSearchString(sorted, 0, size - 1, temp, compType);
			if(leftmost != -1) print(sorted, leftmost, compType);
			else printf("Data not found!\n");
		}
		else if(stricmp(column, "Furnish") == 0){
			Data temp;
			strcpy(temp.Furnish, query_value);
			mergeSort(sorted, 0, size - 1, compFurnish, 1);
			int leftmost = bSearchString(sorted, 0, size - 1, temp, compFurnish);
			if(leftmost != -1) print(sorted, leftmost, compFurnish);
			else printf("Data not found!\n");
		}
}

//Menu for searching data based on column value
void search() {
	int first = 1;
	while(1){
		if(!first){
			system("cls");
			printf("What do you want to do?\n");
			printf("1. Display data\n");
			printf("2. Search data\n");
			printf("3. Sort data\n");
			printf("4. Export data\n");
			printf("5. Exit\n");
			printf("Your choice: 2\n");
		}
		
		char column[1001];
		while(1){
			column[0] = '\0';
			printf("Choose column: "); scanf("%[^\n]", column); getchar();
			if(column[0] == '\0') {
				printf("Chosen column must not be empty!!!\n\n");	
			}
			else if(stricmp(column, "Location") == 0
				||  stricmp(column, "City") == 0
				||  stricmp(column, "Price") == 0
				||  stricmp(column, "Rooms") == 0
				||  stricmp(column, "Bathroom") == 0
				||  stricmp(column, "Carpark") == 0
				||  stricmp(column, "Type") == 0
				||  stricmp(column, "Furnish") == 0) break;
			else printf("Input a valid column name, you can check it through \"1.Display data\" menu.\n\n");
		}
		
		char toSearch[101];
		while(1){
			toSearch[0] = '\0';
			printf("What data do you want to find? "); scanf("%[^\n]", toSearch); getchar();
			if(toSearch[0] == '\0') printf("The data to be searched must not be empty!!!\n\n");
			else if((stricmp(column, "Price") == 0 || stricmp(column, "Rooms") == 0 
			|| stricmp(column, "Bathroom") == 0 || stricmp(column, "Carpark") == 0) && !isNum(toSearch))
			{
				printf("The column %s value must be a number!\n\n", column);
				continue;
			}
			else break;
		}
		
		SelectRow(column, toSearch);
		
		char opt;
		while(1){
			printf("\n\nDo you want to find another data (Y/N, Y for yes, N to go back to main menu)? "); 
			scanf("%c", &opt); getchar();
			if(opt == 'Y' || opt == 'y' || opt == 'N' || opt == 'n') break;
		}
		
		if(opt == 'Y' || opt == 'y')
		{
			first = 0;
			continue;
		}
		else{
			return;
		}
	}
}

//The required function to sort the existing data based on column value and user queries
//of the order (ascending or descending)
void SortBy(char* column, char* ascending_or_descending) {
		int temp = size;
		if(size > 10) temp = 10;
		int order;
		if(!stricmp(ascending_or_descending, "asc")
		|| !stricmp(ascending_or_descending, "asce")
		|| !stricmp(ascending_or_descending, "ascen")
		|| !stricmp(ascending_or_descending, "ascend")
		|| !stricmp(ascending_or_descending, "ascendi")
		|| !stricmp(ascending_or_descending, "ascendin")
		|| !stricmp(ascending_or_descending, "ascending")){
		order = 1;
		}
		else {
			order = 0;
		}
		
		if(stricmp(column, "Price") == 0){
			mergeSort(data, 0, size - 1, compPrice, order);
			printf("Data found. Detail of data:\n");
			printf("Location                  City              Price       Rooms Bathroom    Carpark     Type        Furnish");			
			for(int i = 0; i < temp ; i++){
				printf("\n%-26s%-18s%-12lld%-6d%-12d%-12d%-12s%s", 
				data[i].Location_1, data[i].Location_2, data[i].Price, 
				data[i].Rooms, data[i].Bathrooms, data[i].CarParks,
				data[i].Type, data[i].Furnish);
			}
		}
		else if(stricmp(column, "Rooms") == 0){
			mergeSort(data, 0, size - 1, compRooms, order);
			printf("Data found. Detail of data:\n");
			printf("Location                  City              Price       Rooms Bathroom    Carpark     Type        Furnish");			
			for(int i = 0; i < temp ; i++){
				printf("\n%-26s%-18s%-12lld%-6d%-12d%-12d%-12s%s", 
				data[i].Location_1, data[i].Location_2, data[i].Price, 
				data[i].Rooms, data[i].Bathrooms, data[i].CarParks,
				data[i].Type, data[i].Furnish);
			}
		}
		else if(stricmp(column, "Bathroom") == 0){
			mergeSort(data, 0, size - 1, compBathroom, order);
			printf("Data found. Detail of data:\n");
			printf("Location                  City              Price       Rooms Bathroom    Carpark     Type        Furnish");			
			for(int i = 0; i < temp ; i++){
				printf("\n%-26s%-18s%-12lld%-6d%-12d%-12d%-12s%s", 
				data[i].Location_1, data[i].Location_2, data[i].Price, 
				data[i].Rooms, data[i].Bathrooms, data[i].CarParks,
				data[i].Type, data[i].Furnish);
			}
		}
		else if(stricmp(column, "Carpark") == 0){
			mergeSort(data, 0, size - 1, compCarpark, order);
			printf("Data found. Detail of data:\n");
			printf("Location                  City              Price       Rooms Bathroom    Carpark     Type        Furnish");			
			for(int i = 0; i < temp ; i++){
				printf("\n%-26s%-18s%-12lld%-6d%-12d%-12d%-12s%s", 
				data[i].Location_1, data[i].Location_2, data[i].Price, 
				data[i].Rooms, data[i].Bathrooms, data[i].CarParks,
				data[i].Type, data[i].Furnish);
			}
		}
		else if(stricmp(column, "Location") == 0){
			mergeSort(data, 0, size - 1, compLocation, order);
			printf("Data found. Detail of data:\n");
			printf("Location                  City              Price       Rooms Bathroom    Carpark     Type        Furnish");			
			for(int i = 0; i < temp ; i++){
				printf("\n%-26s%-18s%-12lld%-6d%-12d%-12d%-12s%s", 
				data[i].Location_1, data[i].Location_2, data[i].Price, 
				data[i].Rooms, data[i].Bathrooms, data[i].CarParks,
				data[i].Type, data[i].Furnish);
			}
		}
		else if(stricmp(column, "City") == 0){
			mergeSort(data, 0, size - 1, compCity, order);
			printf("Data found. Detail of data:\n");
			printf("Location                  City              Price       Rooms Bathroom    Carpark     Type        Furnish");			
			for(int i = 0; i < temp ; i++){
				printf("\n%-26s%-18s%-12lld%-6d%-12d%-12d%-12s%s", 
				data[i].Location_1, data[i].Location_2, data[i].Price, 
				data[i].Rooms, data[i].Bathrooms, data[i].CarParks,
				data[i].Type, data[i].Furnish);
			}
		}
		else if(stricmp(column, "Type") == 0){
			mergeSort(data, 0, size - 1, compType, order);
			printf("Data found. Detail of data:\n");
			printf("Location                  City              Price       Rooms Bathroom    Carpark     Type        Furnish");			
			for(int i = 0; i < temp ; i++){
				printf("\n%-26s%-18s%-12lld%-6d%-12d%-12d%-12s%s", 
				data[i].Location_1, data[i].Location_2, data[i].Price, 
				data[i].Rooms, data[i].Bathrooms, data[i].CarParks,
				data[i].Type, data[i].Furnish);
			}
		}
		else if(stricmp(column, "Furnish") == 0){
			mergeSort(data, 0, size - 1, compFurnish, order);
			printf("Data found. Detail of data:\n");
			printf("Location                  City              Price       Rooms Bathroom    Carpark     Type        Furnish");			
			for(int i = 0; i < temp ; i++){
				printf("\n%-26s%-18s%-12lld%-6d%-12d%-12d%-12s%s", 
				data[i].Location_1, data[i].Location_2, data[i].Price, 
				data[i].Rooms, data[i].Bathrooms, data[i].CarParks,
				data[i].Type, data[i].Furnish);
			}
		}
}

//Menu for sorting data based on column value inputted by the user
void sort() {
	int first = 1;
	while(1){
		if(!first){
			system("cls");
			printf("What do you want to do?\n");
			printf("1. Display data\n");
			printf("2. Search data\n");
			printf("3. Sort data\n");
			printf("4. Export data\n");
			printf("5. Exit\n");
			printf("Your choice: 3\n");
		}
		
		char column[1001];
		while(1){
			column[0] = '\0';
			printf("Choose column: "); scanf("%[^\n]", column); getchar();
			if(column[0] == '\0') {
				printf("Chosen column must not be empty!!!\n\n");	
			}
			else if(stricmp(column, "Location") == 0
				||  stricmp(column, "City") == 0
				||  stricmp(column, "Price") == 0
				||  stricmp(column, "Rooms") == 0
				||  stricmp(column, "Bathroom") == 0
				||  stricmp(column, "Carpark") == 0
				||  stricmp(column, "Type") == 0
				||  stricmp(column, "Furnish") == 0) break;
			else printf("Input a valid column name, you can check it through \"1.Display data\" menu.\n\n");
		}
		
		char ascordesc[101];
		while(1){
			ascordesc[0] = '\0';
			printf("Sort ascending or descending? "); scanf("%[^\n]", ascordesc); getchar();
			if(ascordesc[0] == '\0') printf("The data to be searched must not be empty!!!\n\n");
			else if(!stricmp(ascordesc, "asc")
				 || !stricmp(ascordesc, "asce")
				 || !stricmp(ascordesc, "ascen")
				 || !stricmp(ascordesc, "ascend")
				 || !stricmp(ascordesc, "ascendi")
				 || !stricmp(ascordesc, "ascendin")
				 || !stricmp(ascordesc, "ascending")
				 || !stricmp(ascordesc, "desc")
				 || !stricmp(ascordesc, "desce")
				 || !stricmp(ascordesc, "descen")
				 || !stricmp(ascordesc, "descend")
				 || !stricmp(ascordesc, "descendi")
				 || !stricmp(ascordesc, "descendin")
				 || !stricmp(ascordesc, "descending")) break;
			else printf("Please choose ascending (type at least \"asc\") or descending (type at least \"desc\")!\n\n");
		}
		
		SortBy(column, ascordesc);
		
		char opt;
		while(1){
			printf("\n\nDo you want to sort another data (Y/N, Y for yes, N to go back to main menu)? "); 
			scanf("%c", &opt); getchar();
			if(opt == 'Y' || opt == 'y' || opt == 'N' || opt == 'n') break;
		}
		
		if(opt == 'Y' || opt == 'y')
		{
			first = 0;
			continue;
		}
		else{
			return;
		}
	}
}

//Function to check whether the filename inputted by the user is a valid filename.
int isInvalid(char* filename){
	int length = strlen(filename);
	
	for(int i = 0; i < length; i++){
		if(filename[i] == '\\'
		|| filename[i] == '/'
		|| filename[i] == ':'
		|| filename[i] == '?'
		|| filename[i] == '"'
		|| filename[i] == '<'
		|| filename[i] == '>'
		|| filename[i] == '|') return 1;
	}
	
	return 0;
}

//The required function to write the current data state to a csv file which name is given by the user
void Export(char* filename){
	filename = strcat(filename, ".csv");
	FILE* ExportFile = fopen(filename, "w");
	fprintf(ExportFile, "Location,City,Price,Rooms,Bathrooms,CarParks,Type,Furnish\n");
	for(int i = 0; i < size; i++){
		fprintf(ExportFile, "%s,%s,%lld,%d,%d,%d,%s,%s\n", 
		data[i].Location_1, data[i].Location_2, data[i].Price, 
		data[i].Rooms, data[i].Bathrooms, data[i].CarParks,
		data[i].Type, data[i].Furnish);
	}
	if(ExportFile) printf("Data successfully written to file %s!\n", filename);
	fclose(ExportFile);
}

//Menu for exporting data
void exportData() {
	int first = 1;
	while(1){
		if(!first){
			system("cls");
			printf("What do you want to do?\n");
			printf("1. Display data\n");
			printf("2. Search data\n");
			printf("3. Sort data\n");
			printf("4. Export data\n");
			printf("5. Exit\n");
			printf("Your choice: 4\n");
		}
		
		char filename[1001];
		while(1){
			filename[0] = '\0';
			printf("File name: "); scanf("%[^\n]", filename); getchar();
			if(filename[0] == '\0') {
				printf("File name must not be empty!!!\n\n");	
			}
			else if(isInvalid(filename)) printf("A file name can't contain any of the following character: \\/:?\"<>|\n");
			else break;
		}
		
		Export(filename);
		
		char opt;
		while(1){
			printf("\n\nDo you want to export again (Y/N, Y for yes, N to go back to main menu)? "); 
			scanf("%c", &opt); getchar();
			if(opt == 'Y' || opt == 'y' || opt == 'N' || opt == 'n') break;
		}
		
		if(opt == 'Y' || opt == 'y')
		{
			first = 0;
			continue;
		}
		else{
			return;
		}
	}
}

//Menu to exit the program
void exitProgram() {
	int first = 1;
	while(1){
		char opt;
		while(1){
			printf("\n\nAre you sure to exit (Y/N, Y for yes, N to go back to main menu)? "); 
			scanf("%c", &opt); getchar();
			if(opt == 'Y' || opt == 'y' || opt == 'N' || opt == 'n') break;
		}
		
		if(opt == 'Y' || opt == 'y')
		{
			printf("\n\n\n==============Thank you for using this program!==============\n\n\n");
			exit(1);
		}
		else{
			return;
		}
	}
}

//Main menu
void menu(){
	fetchFile();
	while(1){
		int opt;
		while(1){
			system("cls");
			printf("What do you want to do?\n");
			printf("1. Display data\n");
			printf("2. Search data\n");
			printf("3. Sort data\n");
			printf("4. Export data\n");
			printf("5. Exit\n");
			printf("Your choice: "); scanf(" %d", &opt); getchar(); if(opt >= 1 && opt <= 5) break;	
		}
		
		switch(opt){
			case 1:
				display();
				break;
			case 2:
				search();
				break;
			case 3:
				sort();
				break;
			case 4:
				exportData();
				break;
			case 5:
				exitProgram();
				break;
		}
		
	}
	
}

//Main function
int main(){
	menu();
}
