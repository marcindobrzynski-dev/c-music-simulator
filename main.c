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
void add_song(Music* music);
void delete_song();
void create_music(Music** music);
void create_musics(Music*** musics);
void delete_musics();
void play_music();
void play_musics();

int main() {
	srand(time(NULL));
	setlocale(LC_ALL, "Polish");

	Music** musics;
	int option;
	enum Menu menu;

	create_musics(&musics);

	return EXIT_SUCCESS;
}

void create_melody(char song[MUSICAL_NOTES_SIZE]) {
	for (int i = 0; i < MUSICAL_NOTES_SIZE; i++) {
		int random_choice = rand() % MUSICAL_NOTES_SIZE;
		song[i] = MUSICAL_NOTES[random_choice];
	}
}

void add_song(Music* music) {
	int songs_random_length = rand() % 3 + 2;
	Song* songs = (Song*)malloc(sizeof(Song) * songs_random_length);

	if (songs == NULL) {
		printf("Songs is not set succesful. Try again later...");
		exit(0);
	}

	music->songs = songs;

	for (int i = 0; i < songs_random_length; i++) {
		create_melody((songs + i)->song);
		music->songs_count++;
	}
}

void create_music(Music** music) {
	*music = (Music*)malloc(sizeof(Music));

	if (*music == NULL) {
		printf("Music is not set succesful. Try again later...");
		exit(0);
	}

	add_song(*music);
}

void create_musics(Music*** musics) {
	*musics = (Music**)malloc(sizeof(Music*) * MUSICS_LENGTH);

	if (*musics == NULL) {
		printf("Musics is not set succesful. Try again later...");
		exit(0);
	}

	for (int i = 0; i < MUSICS_LENGTH; i++) {
		create_music(*musics + i);
	}
}
