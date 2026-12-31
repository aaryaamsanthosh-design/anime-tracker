#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 1000
#define NAME_LEN 100
#define GENRE_LEN 100

struct Anime {
    char name[NAME_LEN];
    char genre[GENRE_LEN];
    int totalSeasons;
    int totalEpisodes;
    int episodesDone;
};

struct Anime list[MAX];
int count = 0;

void clearInput() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int readInt(int *value) {
    if (scanf("%d", value) != 1) {
        clearInput();
        return 0;
    }
    return 1;
}

int equalsIgnoreCase(const char *a, const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b))
            return 0;
        a++;
        b++;
    }
    return *a == *b;
}

int containsIgnoreCase(const char *text, const char *word) {
    int n = strlen(word);
    if (n == 0) return 0;
    for (int i = 0; text[i]; i++) {
        int j = 0;
        while (j < n && text[i + j] &&
               tolower((unsigned char)text[i + j]) == tolower((unsigned char)word[j]))
            j++;
        if (j == n) return 1;
    }
    return 0;
}

int findAnime(const char *key) {
    for (int i = 0; i < count; i++)
        if (equalsIgnoreCase(list[i].name, key))
            return i;
    return -1;
}

const char* getStatus(struct Anime a) {
    if (a.episodesDone == a.totalEpisodes) return "Finished";
    if (a.episodesDone == 0)               return "Not started";
    return "Watching";
}

void loadFile() {
    FILE *fp = fopen("anime.txt", "r");
    if (fp == NULL) return;
    while (count < MAX &&
           fscanf(fp, " %99[^|]|%99[^|]|%d|%d|%d",
                  list[count].name, list[count].genre,
                  &list[count].totalSeasons, &list[count].totalEpisodes,
                  &list[count].episodesDone) == 5)
        count++;
    fclose(fp);
}

void saveFile() {
    FILE *fp = fopen("anime.txt", "w");
    for (int i = 0; i < count; i++)
        fprintf(fp, "%s|%s|%d|%d|%d\n",
                list[i].name, list[i].genre,
                list[i].totalSeasons, list[i].totalEpisodes,
                list[i].episodesDone);
    fclose(fp);
}

void addAnime() {
    if (count >= MAX) { printf("List is full!\n"); return; }
    struct Anime *a = &list[count];

    printf("Name: ");
    scanf(" %99[^\n]", a->name);

    if (findAnime(a->name) != -1) {
        printf("This anime is already in your list!\n");
        return;
    }

    printf("Genre: ");
    scanf(" %99[^\n]", a->genre);
    printf("Total seasons: ");
    if (!readInt(&a->totalSeasons)) { printf("Invalid number!\n"); return; }
    printf("Total episodes: ");
    if (!readInt(&a->totalEpisodes)) { printf("Invalid number!\n"); return; }
    printf("Episodes watched: ");
    if (!readInt(&a->episodesDone)) { printf("Invalid number!\n"); return; }

    if (a->totalSeasons < 1 || a->totalEpisodes < 1 || a->episodesDone < 0) {
        printf("Invalid numbers!\n");
        return;
    }
    if (a->episodesDone > a->totalEpisodes) {
        printf("Watched episodes can't be more than total episodes!\n");
        return;
    }
    count++;
    saveFile();
    printf("Added!\n");
}

void viewAll() {
    if (count == 0) { printf("Your list is empty.\n"); return; }
    printf("\n%-45s %-40s %-10s %s\n", "Name", "Genre", "Episodes", "Status");
    for (int i = 0; i < count; i++)
        printf("%-45s %-40s %d/%-8d %s\n",
               list[i].name, list[i].genre,
               list[i].episodesDone, list[i].totalEpisodes,
               getStatus(list[i]));
}

void checkOne() {
    char key[NAME_LEN];
    printf("Enter anime name: ");
    scanf(" %99[^\n]", key);

    int i = findAnime(key);
    if (i == -1) {
        printf("Not found in your list.\n");
        return;
    }
    printf("\n--- %s ---\n", list[i].name);
    printf("Genre            : %s\n", list[i].genre);
    printf("Total seasons    : %d\n", list[i].totalSeasons);
    printf("Total episodes   : %d\n", list[i].totalEpisodes);
    printf("Episodes watched : %d\n", list[i].episodesDone);
    printf("Episodes left    : %d\n", list[i].totalEpisodes - list[i].episodesDone);
    printf("Status           : %s\n", getStatus(list[i]));
}

void updateProgress() {
    char key[NAME_LEN];
    int e;
    printf("Enter anime name: ");
    scanf(" %99[^\n]", key);

    int i = findAnime(key);
    if (i == -1) {
        printf("Not found in your list.\n");
        return;
    }
    printf("Episodes watched now (max %d): ", list[i].totalEpisodes);
    if (!readInt(&e)) { printf("Invalid number!\n"); return; }
    if (e < 0 || e > list[i].totalEpisodes) {
        printf("Invalid number!\n");
        return;
    }
    list[i].episodesDone = e;
    saveFile();
    printf("Updated! Status: %s\n", getStatus(list[i]));
}

void filterGenre() {
    char g[GENRE_LEN];
    int found = 0;
    printf("Enter genre: ");
    scanf(" %99[^\n]", g);

    for (int i = 0; i < count; i++) {
        if (containsIgnoreCase(list[i].genre, g)) {
            printf("%s (%s)\n", list[i].name, getStatus(list[i]));
            found = 1;
        }
    }
    if (!found) printf("No anime found in that genre.\n");
}

void deleteAnime() {
    char key[NAME_LEN];
    printf("Enter anime name to delete: ");
    scanf(" %99[^\n]", key);

    int i = findAnime(key);
    if (i == -1) {
        printf("Not found in your list.\n");
        return;
    }
    for (int j = i; j < count - 1; j++)
        list[j] = list[j + 1];
    count--;
    saveFile();
    printf("Deleted!\n");
}

void summary() {
    int fin = 0, inc = 0;

    printf("\n===== COMPLETED =====\n");
    for (int i = 0; i < count; i++) {
        if (list[i].episodesDone == list[i].totalEpisodes)
            printf("%d. %s\n", ++fin, list[i].name);
    }
    if (fin == 0) printf("None yet.\n");

    printf("\n===== INCOMPLETE =====\n");
    for (int i = 0; i < count; i++) {
        if (list[i].episodesDone < list[i].totalEpisodes)
            printf("%d. %s  (%d/%d episodes, %s)\n",
                   ++inc, list[i].name,
                   list[i].episodesDone, list[i].totalEpisodes,
                   getStatus(list[i]));
    }
    if (inc == 0) printf("None. You've finished everything!\n");

    printf("\nTotal: %d  |  Completed: %d  |  Incomplete: %d\n", count, fin, inc);
}

int main() {
    int choice;
    loadFile();

    while (1) {
        printf("\n===== ANIME TRACKER =====\n");
        printf("1. Add anime\n2. View all\n3. Check one anime\n");
        printf("4. Update progress\n5. Search by genre\n");
        printf("6. Delete anime\n7. Summary\n8. Exit\n");
        printf("Choice: ");
        if (!readInt(&choice)) {
            printf("Please enter a number.\n");
            continue;
        }

        switch (choice) {
            case 1: addAnime();       break;
            case 2: viewAll();        break;
            case 3: checkOne();       break;
            case 4: updateProgress(); break;
            case 5: filterGenre();    break;
            case 6: deleteAnime();    break;
            case 7: summary();        break;
            case 8: return 0;
            default: printf("Invalid choice.\n");
        }
    }
}
