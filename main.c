#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

#define MUSICAL_NOTES_SIZE 8
#define MUSICS_LENGTH 2

const char MUSICAL_NOTES[MUSICAL_NOTES_SIZE] = { 'A', 'B', 'C', 'D', 'E', 'F', 'E', 'P' };

typedef enum {
	PLAY = 1,
	ADD_BEAT,
	DELETE_BEAT,
	LOGOUT
} Menu;

typedef struct {
	char song[MUSICAL_NOTES_SIZE];
} Song;

typedef struct {
	int songs_count;
	Song* songs;
} Music;

void create_melody(char song[]);
void add_song(Music** music);
void delete_song();
void create_music(Music** music);
void create_musics(Music*** musics);
void delete_music(Music** music);
void delete_musics(Music*** musics);
void play_music(Music** music);
void play_musics(Music*** musics);

int main() {
	srand(time(NULL));
	setlocale(LC_ALL, "Polish");

	Music** musics;
	int option;
	enum Menu menu;

	create_musics(&musics);
	play_musics(&musics);
	
	int random_music = rand() % 2;
	add_song(musics[random_music]);

	delete_musics(&musics);

	return EXIT_SUCCESS;
}

void create_melody(char song[MUSICAL_NOTES_SIZE]) {
	for (int i = 0; i < MUSICAL_NOTES_SIZE; i++) {
		int random_choice = rand() % MUSICAL_NOTES_SIZE;
		song[i] = MUSICAL_NOTES[random_choice];
	}
}

void create_music(Music** music) {
	*music = (Music*)malloc(sizeof(Music));

	if (*music == NULL) {
		printf("Music is not set succesful. Try again later...");
		return;
	}

	int songs_random_length = rand() % 3 + 2;
	(*music)->songs = (Song*)malloc(sizeof(Song) * songs_random_length);

	if ((*music)->songs == NULL) {
		printf("Songs is not set succesful. Try again later...");
		return;
	}

	(*music)->songs_count = songs_random_length;

	for (int i = 0; i < (*music)->songs_count; i++) {
		create_melody((*music)->songs[i].song);
	}
}

void create_musics(Music*** musics) {
	*musics = (Music**)malloc(sizeof(Music*) * MUSICS_LENGTH);

	if (*musics == NULL) {
		printf("Musics is not set succesful. Try again later...");
		return;
	}

	for (int i = 0; i < MUSICS_LENGTH; i++) {
		create_music(*musics + i);
	}
}

void play_music(Music** music) {
	for (int j = 0; j < (*music)->songs_count; j++) {
		printf("Song %d: | ", j + 1);

		for (int k = 0; k < MUSICAL_NOTES_SIZE; k++) {
			char note = (*music)->songs[j].song[k];
			printf("%c ", note == 'P' ? '-' : note);

			if ((k + 1) % 4 == 0) printf("| ");
		}
		printf("\n");
	}
}

void play_musics(Music*** musics) {
	printf("Playing music...\n");
	printf("==================");

	for (int i = 0; i < MUSICS_LENGTH; i++) {
		printf("\nMusic %d:\n", i + 1);

		play_music(*musics + i);
	}
	printf("==================\n");
}

void delete_music(Music** music) {
	if (*music == NULL) return;

	free((*music)->songs);
	(*music)->songs = NULL;

	free(*music);
	*music = NULL;
}

void delete_musics(Music*** musics) {
	if (*musics == NULL) return;

	for (int i = 0; i < MUSICS_LENGTH; i++) {
		delete_music(*musics + i);
	}

	free(*musics);
	*musics = NULL;
}

void add_song(Music* music) {
	if (music == NULL) return;

	Song* temp = (Song*)realloc(music->songs, sizeof(Song) * (music->songs_count + 1));

	if (temp == NULL) {
		printf("Add new song is not set succesful. Try again later...");
		return;
	}

	music->songs = temp;
	create_melody(music->songs[music->songs_count].song);
	music->songs_count += 1;
}
