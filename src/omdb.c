#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"head.h"

void search(const char *movie, const char *tv_series, const char *video_game);
void add();
void watchlist();
void password();
void terminal();
int id(const char *filename, const char *title);
void remover(const char *filename, const char *title);



void Genres(const char* genre_str, int media_type) {
    char genre_copy[100];
    strcpy(genre_copy, genre_str);
    char *genre_token = strtok(genre_copy, ",");
    printf("Genres: ");

    while (genre_token != NULL) {
        int genre_num = atoi(genre_token);
        const char* genre_name;

        switch(media_type) {
            case 1: genre_name = MovieGenre(genre_num); break;
            case 2: genre_name = TVSeriesGenre(genre_num); break;
            case 3: genre_name = VideoGameGenre(genre_num); break;
            default: genre_name = "Unknown Genre";
        }

        printf("%s, ", genre_name);

        genre_token = strtok(NULL, ",");
    }
    printf("\b\b \n");
}

int main(){

    int option;
    printf("\n\n\n");
    intro();
    printf("\n\n\n");

    while (1) {
        printf("1. Search Title\n"
               "2. Add Title\n"
               "3. Watchlist\n"
               "4. Read Me\n"
               "5. Change Password\n"
               "6. Exit\n\n");

        printf("Select an option (1-6): ");
        scanf("%d", &option);

        switch (option) {
            case 1:
                search("../data/movies.txt", "../data/tv_series.txt", "../data/video_games.txt");
                break;
            case 2:
                add();
                break;
            case 3:
                watchlist();
                break;
            case 4:
                readMe();
                terminal();
                break;
            case 5:
                password();
                break;
            case 6:
                printf("Exiting program....\n");
                exit(0);
            default:
                printf("\nInvalid option.\nPlease select a valid option between (1-6):\n");
                continue;
        }
        break;
    }

    return 0;
}

void search(const char *movie, const char *tv_series, const char *video_game) {
    int option, search_option, genre_choice, year_from, year_to, rating_choice;
    char keyword[100], line[50000], *token, *token1;
    const char *current_watchlist;
    FILE *fp;
    int found = 0, match_count = 0, line_count = 0, count = 0;

    Title current_title;

    printf("1. Movies\n2. TV Series\n3. Video Games\n");
    printf("\nSelect an Option(1-3): ");
    scanf("%d", &option);

    switch(option)
    {
        case 1: fp = fopen(movie, "r");
                current_watchlist = "../data/movies_watchlist.txt";
                break;
        case 2: fp = fopen(tv_series, "r");
                current_watchlist = "../data/tv_series_watchlist.txt";
                break;
        case 3: fp = fopen(video_game, "r");
                current_watchlist = "../data/video_games_watchlist.txt";
                break;
        default: printf("\nInvalid Input.\nTry again!\n");terminal();
    }

    if (fp == NULL)
    {
        printf("\nError opening file!\n");
        return;
    }

    printf("\n1. Search by name\n2. Search by genre\n");
    printf("Enter choice: ");
    scanf("%d", &search_option);

    if (search_option != 1 && search_option != 2)
    {
        printf("\nInvalid search option.\n");
        terminal();
    }

    if (search_option == 1)
    {
        printf("\nEnter keyword: ");
        getchar();
        fgets(keyword, sizeof(keyword), stdin);
        keyword[strcspn(keyword, "\n")] = '\0';

        printf("\n=== Search Results ===\n");
        while (fgets(line, sizeof(line), fp)) {
            char temp_line[50000];
            strcpy(temp_line, line);
            line_count++;

            token = strtok(temp_line, "|");
            if (token != NULL && strstr(token, keyword) != NULL)
            {
                match_count++;
                printf("\nMatch #%d:\n", match_count);
                printf("Title: %s\n", token);
                found = 1;

                token1 = strtok(NULL, "|");
                if (token1) printf("Synopsis: %s\n", token1);

                token1 = strtok(NULL, "|");
                if (token1) printf("Year: %s\n", token1);

                token1 = strtok(NULL, "/");
                if (token1)
                {
                    int rating = atoi(token1);
                    printf("Rating: ");
                    switch(rating) {
                        case 1: printf("Very High (8.6-10)\n"); break;
                        case 2: printf("High (7.6-8.5)\n"); break;
                        case 3: printf("Medium (6.1-7.5)\n"); break;
                        case 4: printf("Low (0-6.0)\n"); break;
                        default: printf("Unknown\n");
                    }
                }

                token1 = strtok(NULL, "/");
                if (token1) Genres(token1, option);
                int watch = id(current_watchlist, token);

                if (watch == 0)
                {
                    int watchlist_choice;
                    printf("\nAdd to Watchlist?\n1. No\n2. Yes\nChoice: ");
                    scanf("%d", &watchlist_choice);
                    if (watchlist_choice == 2)
                    {
                        FILE *watchlist_fp;
                        watchlist_fp = fopen(current_watchlist, "a");

                        fprintf(watchlist_fp, "%s", line);
                        fclose(watchlist_fp);
                        printf("Added to watchlist!\n");
                    }
                }
                else
                {
                    int watchlist_choice;
                    printf("\nRemove from Watchlist?\n1. No\n2. Yes\nChoice: ");
                    scanf("%d", &watchlist_choice);

                    if (watchlist_choice == 2)
                    {
                        fclose(fp);
                        remover(current_watchlist, token);
                        fp = fopen(current_watchlist, "r");
                        for(int i=1;i<(line_count-count);i++)
                            fgets(line, sizeof(line), fp);
                        count++;
                    }
                }
                printf("\n------------------------\n");
            }
        }
    }
    else if (search_option == 2)
    {
        printf("\nChoose genre:\n");
        if (option == 1)
        {
            printf("1. Action\n"
                "2. Adventure\n"
                "3. Animation\n"
                "4. Comedy\n"
                "5. Crime\n"
                "6. Drama\n"
                "7. Fantasy\n"
                "8. Horror\n"
                "9. Mystery\n"
                "10. Romance\n"
                "11. Science Fiction (Sci-Fi)\n"
                "12. Thriller\n"
                "13. War\n"
                "14. Western\n"
                "15. Documentary\n"
                "16. Musical\n"
                "17. Family\n"
                "18. Sports\n"
                "19. History\n"
                "20. Biography\n"
                "21. Dark Comedy\n"
                "22. Superhero\n"
                "23. Film Noir\n"
                "24. Tragedy\n"
                "25. Short\n");
        }
        else if (option == 2)
        {
            printf("1. Action\n"
                "2. Adventure\n"
                "3. Animation\n"
                "4. Comedy\n"
                "5. Crime\n"
                "6. Drama\n"
                "7. Fantasy\n"
                "8. Horror\n"
                "9. Mystery\n"
                "10. Romance\n"
                "11. Science Fiction (Sci-Fi)\n"
                "12. Thriller\n"
                "13. War\n"
                "14. Western\n"
                "15. Documentary\n"
                "16. Musical\n"
                "17. Family\n"
                "18. Sports\n"
                "19. History\n"
                "20. Biography\n"
                "21. Mockumentary\n"
                "22. Dark Comedy\n"
                "23. Reality TV\n"
                "24. Game Show\n"
                "25. Talk Show\n"
                "26. News\n"
                "27. Superhero\n");
        }
        else if (option==3)
        {
            printf("1. Action\n"
                "2. Adventure\n"
                "3. Role-Playing Game (RPG)\n"
                "4. Simulation\n"
                "5. Strategy\n"
                "6. Sports\n"
                "7. Fighting\n"
                "8. Puzzle\n"
                "9. Horror\n"
                "10. Indie\n"
                "11. Sandbox\n"
                "12. Survival\n"
                "13. Platformer\n"
                "14. Stealth\n"
                "15. Visual Novel\n"
                "16. Musical\n"
                "17. Comedy\n"
                "18. Science Fiction (Sci-Fi)\n"
                "19. Fantasy\n"
                "20. Sports\n"
                "21. Drama\n"
                "22. First Person\n"
                "23. Multiplayer\n");
        }

        printf("\nEnter genre number: ");
        scanf("%d", &genre_choice);

        const char* selected_genre;
        switch(option) {
            case 1: selected_genre = MovieGenre(genre_choice); break;
            case 2: selected_genre = TVSeriesGenre(genre_choice); break;
            case 3: selected_genre = VideoGameGenre(genre_choice); break;
            default: selected_genre = "Unknown";
        }
        printf("Selected genre: %s\n", selected_genre);

        printf("\nFilter options:\n");
        printf("1. Filter by year\n2. Filter by rating\n");
        printf("Enter choice: ");
        int filter_choice;
        scanf("%d", &filter_choice);

        if (filter_choice == 1)
        {
            printf("From year: ");
            scanf("%d", &year_from);
            printf("To year: ");
            scanf("%d", &year_to);
        }
        else if (filter_choice == 2)
        {
            printf("\nChoose rating range:\n");
            printf("1. Very High (8.6-10)\n"
                   "2. High (7.6-8.5)\n"
                   "3. Medium (6.1-7.5)\n"
                   "4. Low (0-6.0)\n");
            printf("Enter choice: ");
            scanf("%d", &rating_choice);
        }
        else
        {
            printf("\nInvalid filter choice.\n");
            fclose(fp);
            return;
        }

        printf("\n=== Search Results ===\n");

        while (fgets(line, sizeof(line), fp))
        {
            char temp_line[50000];
            strcpy(temp_line, line);
            line_count++;

            token1 = strtok(temp_line, "|");
            if (token1) strncpy(current_title.title, token1, sizeof(current_title.title) - 1);

            token = strtok(NULL, "|");
            if (token) strncpy(current_title.synopsis, token, sizeof(current_title.synopsis) - 1);

            token = strtok(NULL, "|");
            if (token) current_title.year = atoi(token);

            token = strtok(NULL, "/");
            if (token) current_title.rating = atoi(token);

            token = strtok(NULL, "/");
            if (!token) continue;

            char genre_str[100];
            strncpy(genre_str, token, sizeof(genre_str) - 1);

            char *genre_token = strtok(genre_str, ",");
            int genre_found = 0;

            while (genre_token != NULL && !genre_found)
            {
                if (atoi(genre_token) == genre_choice)
                {
                    genre_found = 1;
                }
                genre_token = strtok(NULL, ",");
            }

            if (genre_found)
            {
                int matches_filter = 0;
                if (filter_choice == 1)
                {
                    if (current_title.year >= year_from && current_title.year <= year_to)
                    {
                        matches_filter = 1;
                    }
                }
                else if (filter_choice == 2)
                {
                    if (current_title.rating == rating_choice)
                    {
                        matches_filter = 1;
                    }
                }
                else
                {
                    printf("\nInvalid filter choice.\n");
                    fclose(fp);
                    return ;
                }

                if (matches_filter)
                {
                    match_count++;
                    printf("\nMatch #%d:\n", match_count);
                    printf("Title: %s\n", current_title.title);
                    printf("Synopsis: %s\n", current_title.synopsis);
                    printf("Year: %d\n", current_title.year);
                    printf("Rating: ");
                    switch(current_title.rating)
                    {
                        case 1: printf("Very High (8.6-10)\n"); break;
                        case 2: printf("High (7.6-8.5)\n"); break;
                        case 3: printf("Medium (6.1-7.5)\n"); break;
                        case 4: printf("Low (0-6.0)\n"); break;
                        default: printf("Unknown\n");
                    }

                    Genres(token, option);
                    found = 1;

                    int watch = id(current_watchlist, token1);

                    if (watch == 0)
                    {
                        int watchlist_choice;
                        printf("\nAdd to Watchlist?\n1. No\n2. Yes\nChoice: ");
                        scanf("%d", &watchlist_choice);
                        if (watchlist_choice == 2)
                        {
                            FILE *watchlist_fp;
                            watchlist_fp = fopen(current_watchlist, "a");

                            fprintf(watchlist_fp, "%s", line);
                            fclose(watchlist_fp);
                            printf("Added to watchlist!\n");
                        }
                    }
                    else
                    {
                        int watchlist_choice;
                        printf("\nRemove from Watchlist?\n1. No\n2. Yes\nChoice: ");
                        scanf("%d", &watchlist_choice);

                        if (watchlist_choice == 2)
                        {
                            fclose(fp);
                            remover(current_watchlist, token1);
                            fp = fopen(current_watchlist, "r");
                            for(int i=1;i<(line_count-count);i++)
                                fgets(line, sizeof(line), fp);
                            count++;
                        }
                    }
                    printf("\n------------------------\n");
                }
            }
        }
    }

    if (!found)
    {
        printf("\nNo matching titles found!\n");
    }
    else
    {
        printf("\nTotal matches found: %d\n", match_count);
    }

    fclose(fp);
    terminal();
}

void add(){
    char pass[50], pass1[50];
    FILE *pf;
    pf = fopen("../data/patch.txt","r");
    while(!feof(pf))
    {
        fscanf(pf,"%s",pass);
    }
    printf("\nEnter Password: ");
    getchar();
    fgets(pass1,50,stdin);
    pass1[strcspn(pass1,"\n")]='\0';
    if(strcmp(pass,pass1)!=0)
    {
        printf("Incorrect password.");
        terminal();
    }
    int option,n;
    FILE *fp;
    printf("Enter title type: ");
    printf("\n1.Movies\n"
            "2.TV series\n"
            "3.Video games\n");
            printf("\nEnter choice(1-3): ");
    scanf("%d",&option);
    switch (option){
        case 1:

            fp=fopen("../data/movies.txt","a+");
            Title movie;
            printf("Enter movie title: ");
            getchar();
            fgets(movie.title,100,stdin);
            movie.title[strcspn(movie.title,"\n")]='\0';
            printf("Enter movie synopsis: ");
            fgets(movie.synopsis,50000,stdin);
            movie.synopsis[strcspn(movie.synopsis,"\n")]='\0';
            printf("Available genres: \n");
            printf("1. Action\n"
            "2. Adventure\n"
            "3. Animation\n"
            "4. Comedy\n"
            "5. Crime\n"
            "6. Drama\n"
            "7. Fantasy\n"
            "8. Horror\n"
            "9. Mystery\n"
            "10. Romance\n"
            "11. Science Fiction (Sci-Fi)\n"
            "12. Thriller\n"
            "13. War\n"
            "14. Western\n"
            "15. Documentary\n"
            "16. Musical\n"
            "17. Family\n"
            "18. Sports\n"
            "19. History\n"
            "20. Biography\n"
            "21. Dark Comedy\n"
            "22. Superhero\n"
            "23. Film Noir\n"
            "24. Tragedy\n"
            "25. Short\n");

            printf("\nEnter no. of genres to input: ");
            scanf("%d",&n);
            printf("\nEnter choice(1-25): \n");
            for(int i=0;i<n;i++){
                while(1){
                    scanf("%d",&movie.genre[i]);
                    switch (movie.genre[i]){
                        case 1: case 2: case 3: case 4:
                        case 5: case 6: case 7: case 8:
                        case 9: case 10: case 11: case 12:
                        case 13: case 14: case 15: case 16:
                        case 17: case 18: case 19: case 20:
                        case 21: case 22: case 23: case 24: case 25: break;
                        default:
                            printf("\nInvalid input. Please choose between 1-25.\n");
                            continue;
                    }
                    break;
                }
            }
            printf("\nEnter Release Year: ");
            scanf("%d",&movie.year);
            printf("\nEnter Rating of %s :",movie.title);
            while(1){
                printf("\n1.Very High (8.6-10)\n"
                        "2.High (7.6-8.5)\n"
                        "3.medium (6.1-7.5)\n"
                        "4.Low (1-6.0)\n");
                printf("Enter Choice(1-4): ");
                scanf("%d",&movie.rating);
                switch(movie.rating){
                    case 1: case 2: case 3: case 4: break;
                    default:
                    printf("\nInvalid input. Please enter choice between (1-4): ");
                    continue;
                }
                break;
            }
            fprintf(fp,"%s|%s|%d|%d|/",movie.title,movie.synopsis,movie.year,movie.rating);
            for(int i=0;i<n;i++){
                fprintf(fp,"%d,",movie.genre[i]);
            }
            fprintf(fp,"/\n");
            fclose(fp);
        break;
        case 2:

        fp=fopen("../data/tv_series.txt","a+");
        Title tv_series;
        printf("Enter TV series title: ");
        getchar();
        fgets(tv_series.title,100,stdin);
        tv_series.title[strcspn(tv_series.title,"\n")]='\0';
        printf("Enter TV Series synopsis: ");
        fgets(tv_series.synopsis,50000,stdin);
        tv_series.synopsis[strcspn(tv_series.synopsis,"\n")]='\0';
        printf("Available genres: \n");
        printf("1. Action\n"
            "2. Adventure\n"
            "3. Animation\n"
            "4. Comedy\n"
            "5. Crime\n"
            "6. Drama\n"
            "7. Fantasy\n"
            "8. Horror\n"
            "9. Mystery\n"
            "10. Romance\n"
            "11. Science Fiction (Sci-Fi)\n"
            "12. Thriller\n"
            "13. War\n"
            "14. Western\n"
            "15. Documentary\n"
            "16. Musical\n"
            "17. Family\n"
            "18. Sports\n"
            "19. History\n"
            "20. Biography\n"
            "21. Mockumentary\n"
            "22. Dark Comedy\n"
            "23. Reality TV\n"
            "24. Game Show\n"
            "25. Talk Show\n"
            "26. News\n"
            "27. Superhero\n");

        printf("\nEnter no. of genres to input: ");
        scanf("%d",&n);
        printf("\nEnter choice(1-27): \n");
        for(int i=0;i<n;i++){
                while(1){
                    scanf("%d",&tv_series.genre[i]);
                    switch (tv_series.genre[i]){
                        case 1: case 2: case 3: case 4:
                        case 5: case 6: case 7: case 8:
                        case 9: case 10: case 11: case 12:
                        case 13: case 14: case 15: case 16: case 17:
                        case 18: case 19: case 20: case 21: case 22:
                        case 23: case 24: case 25: case 26: case 27: break;
                        default:
                            printf("\nInvalid input. Please choose between 1-27.\n");
                            continue;
                    }
                    break;
                }
        }
        printf("\nEnter Release Year: ");
        scanf("%d",&tv_series.year);
        printf("\nEnter Rating of %s :",tv_series.title);
            while(1){
                printf("\n1.Very High (8.6-10)\n"
                        "2.High (7.6-8.5)\n"
                        "3.medium (6.1-7.5)\n"
                        "4.Low (1-6.0)\n");
                printf("Enter Choice(1-4): ");
                scanf("%d",&tv_series.rating);
                switch(tv_series.rating){
                    case 1: case 2: case 3: case 4: break;
                    default:
                    printf("\nInvalid input. Please enter choice between (1-4): ");
                    continue;
                }
                break;
            }
        fprintf(fp,"%s|%s|%d|%d|/",tv_series.title,tv_series.synopsis,tv_series.year,tv_series.rating);
        for(int i=0;i<n;i++){
            fprintf(fp,"%d,",tv_series.genre[i]);
        }
        fprintf(fp,"/\n");
        fclose(fp);

            break;
            case 3:

            fp=fopen("../data/video_games.txt","a+");
            Title video_games;
            printf("Enter Video Game title: ");
            getchar();
            fgets(video_games.title,100,stdin);
            video_games.title[strcspn(video_games.title,"\n")]='\0';
            printf("Enter Video Game synopsis: ");
            fgets(video_games.synopsis,50000,stdin);
            video_games.synopsis[strcspn(video_games.synopsis,"\n")]='\0';
            printf("Available genres: \n");
            printf("1. Action\n"
                "2. Adventure\n"
                "3. Role-Playing Game (RPG)\n"
                "4. Simulation\n"
                "5. Strategy\n"
                "6. Sports\n"
                "7. Fighting\n"
                "8. Puzzle\n"
                "9. Horror\n"
                "10. Indie\n"
                "11. Sandbox\n"
                "12. Survival\n"
                "13. Platformer\n"
                "14. Stealth\n"
                "15. Visual Novel\n"
                "16. Musical\n"
                "17. Comedy\n"
                "18. Science Fiction (Sci-Fi)\n"
                "19. Fantasy\n"
                "20. Sports\n"
                "21. Drama\n"
                "22. First Person\n"
                "23. Multiplayer\n");

            printf("\nEnter no. of genres to input: ");
            scanf("%d",&n);
            printf("\nEnter choice(1-23): \n");
            for(int i=0;i<n;i++){
                while(1){
                    scanf("%d",&video_games.genre[i]);
                    switch (video_games.genre[i]){
                        case 1: case 2: case 3: case 4:
                        case 5: case 6: case 7: case 8:
                        case 9: case 10: case 11: case 12:
                        case 13: case 14: case 15: case 16:
                        case 17: case 18: case 19: case 20:
                        case 21: case 22: case 23: break;
                        default:
                            printf("\nInvalid input. Please choose between 1-23.\n");
                            continue;
                    }
                    break;
                }
            }
            printf("\nEnter Release Year: ");
            scanf("%d",&video_games.year);
            printf("\nEnter Rating of %s :",video_games.title);
            while(1){
                printf("\n1.Very High (8.6-10)\n"
                        "2.High (7.6-8.5)\n"
                        "3.medium (6.1-7.5)\n"
                        "4.Low (1-6.0)\n");
                printf("Enter Choice(1-4): ");
                scanf("%d",&video_games.rating);
                switch(video_games.rating){
                    case 1: case 2: case 3: case 4: break;
                    default:
                    printf("\nInvalid input. Please enter choice between (1-4): ");
                    continue;
                }
                break;
            }
            fprintf(fp,"%s|%s|%d|%d|/",video_games.title,video_games.synopsis,video_games.year,video_games.rating);
            for(int i=0;i<n;i++)
            {
                fprintf(fp,"%d,",video_games.genre[i]);
            }
            fprintf(fp,"/\n");
            fclose(fp);

            break;
            default:
            printf("\nInvalid Input.\n Try again.");
            add();
    }
    printf("\nTitle added successfully!");
    terminal();
}


void watchlist(){
    char *token, *token1, line[50000];
    int option;
    FILE *fp;
    printf("Do you want to filter your watchlist?\n1. Yes\n2. No\n");
    scanf("%d",&option);
    switch (option)
    {
        case 1:
            search("../data/movies_watchlist.txt", "../data/tv_series_watchlist.txt", "../data/video_games_watchlist.txt");
            break;
        case 2:
            printf("1. Movies\n2. TV Series\n3. Video Games\n");
            printf("\nSelect an Option(1-3): ");
            scanf("%d", &option);

            const char* current_file;
            switch(option)
            {
                case 1: current_file = "../data/movies_watchlist.txt"; break;
                case 2: current_file = "../data/tv_series_watchlist.txt"; break;
                case 3: current_file = "../data/video_games_watchlist.txt"; break;
                default: printf("Invalid input."); terminal();
            }

            fp = fopen(current_file, "r");
            if (fp == NULL) {
                printf("Error opening file.\n");
                terminal();
            }

            int count=0, entry = 0;
            while (fgets(line, sizeof(line), fp)) {
                char temp_line[50000];
                strcpy(temp_line, line);

                token = strtok(temp_line, "|");
                if (token != NULL)
                {
                    entry++;
                    printf("Title no.%d:\n\n",entry);
                    printf("Title: %s\n", token);

                    token1 = strtok(NULL, "|");
                    if (token1) printf("Synopsis: %s\n", token1);

                    token1 = strtok(NULL, "|");
                    if (token1) printf("Year: %s\n", token1);

                    token1 = strtok(NULL, "/");
                    if (token1)
                    {
                        int rating = atoi(token1);
                        printf("Rating: ");
                        switch(rating) {
                            case 1: printf("Very High (8.6-10)\n"); break;
                            case 2: printf("High (7.6-8.5)\n"); break;
                            case 3: printf("Medium (6.1-7.5)\n"); break;
                            case 4: printf("Low (0-6.0)\n"); break;
                            default: printf("Unknown\n");
                        }
                    }

                    token1 = strtok(NULL, "/");
                    if (token1) Genres(token1, option);

                    int watchlist_choice;
                    printf("\nRemove from Watchlist?\n1. No\n2. Yes\nChoice: ");
                    scanf("%d", &watchlist_choice);

                    if (watchlist_choice == 2)
                    {
                        fclose(fp);
                        remover(current_file, token);
                        fp = fopen(current_file, "r");
                        for(int i=1;i<(entry-count);i++)
                            fgets(line, sizeof(line), fp);
                        count++;
                    }
                    printf("\n------------------------\n");
                }
            }
            fclose(fp);
            if(entry == 0) printf("No titles available in the watchlist.\n");
            break;

        default:
            printf("Invalid input.\nPlease try again.\n");
            terminal();
    }

    terminal();

}

void remover(const char *filename, const char *title) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening watchlist file.\n");
        terminal();
    }

    FILE *temp_fp = fopen("temp_watchlist.txt", "w");
    if (temp_fp == NULL) {
        printf("Error creating temporary file.\n");
        fclose(fp);
        terminal();
    }

    char line[50000];
    int found = 0;

    while (fgets(line, sizeof(line), fp)) {
        char temp_line[50000];
        strcpy(temp_line, line);
        char *token = strtok(temp_line, "|");

        if (token && strcmp(token, title) == 0) {
            found = 1;
            continue;
        }

        fprintf(temp_fp, "%s", line);
    }

    fclose(fp);
    fclose(temp_fp);

    if (found) {
        remove(filename);
        rename("temp_watchlist.txt", filename);
        printf("Title \"%s\" removed from watchlist.\n", title);
    } else {
        printf("Title \"%s\" not found in watchlist.\n", title);
        remove("temp_watchlist.txt");
    }
}

int id(const char *filename, const char *title) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening watchlist file.\n");
        return 0;
    }

    char line[50000];
    while (fgets(line, sizeof(line), fp)) {
        char temp_line[50000];
        strcpy(temp_line, line);
        char *token = strtok(temp_line, "|");

        if (token && strcmp(token, title) == 0) {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}


void password(){
    char pass[50],pass1[50],pass2[50],pass3[50];
    FILE *fp;
    fp = fopen("../data/patch.txt", "r");
    fscanf(fp,"%s",pass);
    printf("Enter old password: ");
    getchar();
    fgets(pass1,50,stdin);
    pass1[strcspn(pass1,"\n")]='\0';
    if(strcmp(pass,pass1)==0)
    {
        printf("Enter new password: ");
        fgets(pass2,50,stdin);
        pass2[strcspn(pass2,"\n")]='\0';
        printf("Confirm password: ");
        fgets(pass3,50,stdin);
        pass3[strcspn(pass3,"\n")]='\0';
        if(strcmp(pass2,pass3)==0)
        {
            fclose(fp);
            fp = fopen("../data/patch.txt", "w+");
            fprintf(fp,"%s",pass2);
            fclose(fp);
            terminal();
        }
        else
        {
            printf("Passwords don't match. Please try again.");
            fclose(fp);
            password();
        }
    }
    else
    {
        printf("Incorrect password.\n");
        terminal();
    }
}

void terminal(){
    int option;
    printf("\n\n1. Main Menu\n2. Exit.\n\n");
    scanf("%d",&option);
    switch (option)
    {
        case 1:
           main();
        case 2:
            printf("Exiting program....\n");
            exit(0);
        default:
            printf("Invalid input. Please try again.\n");
            terminal();
    }
}

