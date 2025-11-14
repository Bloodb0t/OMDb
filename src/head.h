const char* MovieGenre(int genre_num);
const char* TVSeriesGenre(int genre_num);
const char* VideoGameGenre(int genre_num);
void intro();
void readMe();

typedef struct{
    char title[100];
    char synopsis[50000];
    int genre[10];
    int type,year,rating;
}Title;

void intro(){
     printf("\t\t\t\t OOOO     M   M     DDDD     BBBB\n");
     printf("\t\t\t\tO    O    MM MM     D   D    B   B\n");
     printf("\t\t\t\tO    O    M M M     D   D    BBBB\n");
     printf("\t\t\t\tO    O    M   M     D   D    B   B\n");
     printf("\t\t\t\t OOOO     M   M     DDDD     BBBB\n");
}

void readMe(){
    char rdme;
    FILE *fp;
    fp = fopen("data/Read me.txt","r");
    while(!feof(fp))
    {
        rdme = fgetc(fp);
        printf("%c",rdme);
    }
    fclose(fp);
}


const char* MovieGenre(int genre_num) {
    switch(genre_num) {
        case 1: return "Action";
        case 2: return "Adventure";
        case 3: return "Animation";
        case 4: return "Comedy";
        case 5: return "Crime";
        case 6: return "Drama";
        case 7: return "Fantasy";
        case 8: return "Horror";
        case 9: return "Mystery";
        case 10: return "Romance";
        case 11: return "Science Fiction (Sci-Fi)";
        case 12: return "Thriller";
        case 13: return "War";
        case 14: return "Western";
        case 15: return "Documentary";
        case 16: return "Musical";
        case 17: return "Family";
        case 18: return "Sports";
        case 19: return "History";
        case 20: return "Biography";
        case 21: return "Dark Comedy";
        case 22: return "Superhero";
        case 23: return "Film Noir";
        case 24: return "Tragedy";
        case 25: return "Short";
        default: return "Unknown Genre";
    }
}
const char* TVSeriesGenre(int genre_num) {
    switch(genre_num) {
        case 1: return "Action";
        case 2: return "Adventure";
        case 3: return "Animation";
        case 4: return "Comedy";
        case 5: return "Crime";
        case 6: return "Drama";
        case 7: return "Fantasy";
        case 8: return "Horror";
        case 9: return "Mystery";
        case 10: return "Romance";
        case 11: return "Science Fiction (Sci-Fi)";
        case 12: return "Thriller";
        case 13: return "War";
        case 14: return "Western";
        case 15: return "Documentary";
        case 16: return "Musical";
        case 17: return "Family";
        case 18: return "Sports";
        case 19: return "History";
        case 20: return "Biography";
        case 21: return "Mockumentary";
        case 22: return "Dark Comedy";
        case 23: return "Reality TV";
        case 24: return "Game Show";
        case 25: return "Talk Show";
        case 26: return "News";
        case 27: return "Superhero";
        default: return "Unknown Genre";
    }
}
const char* VideoGameGenre(int genre_num) {
    switch(genre_num) {
        case 1: return "Action";
        case 2: return "Adventure";
        case 3: return "Role-Playing Game (RPG)";
        case 4: return "Simulation";
        case 5: return "Strategy";
        case 6: return "Sports";
        case 7: return "Fighting";
        case 8: return "Puzzle";
        case 9: return "Horror";
        case 10: return "Indie";
        case 11: return "Sandbox";
        case 12: return "Survival";
        case 13: return "Platformer";
        case 14: return "Stealth";
        case 15: return "Visual Novel";
        case 16: return "Musical";
        case 17: return "Comedy";
        case 18: return "Science Fiction (Sci-Fi)";
        case 19: return "Fantasy";
        case 20: return "Sports";
        case 21: return "Drama";
        case 22: return "First Person";
        case 23: return "Multiplayer";
        default: return "Unknown Genre";
    }
}

