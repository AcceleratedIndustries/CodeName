#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/stat.h>
#include <errno.h>

#define MAX_WORD_LEN 256
#define MAX_WORDS 1000
#define MAX_RETRIES 100
#define CONFIG_DIR "/.config/CodeName"

static const char *adjectives_content =
"Agile\n"
"Bold\n"
"Crystal\n"
"Silent\n"
"Golden\n"
"Iron\n"
"Crimson\n"
"Azure\n"
"Jade\n"
"Quantum\n"
"Cosmic\n"
"Electric\n"
"Midnight\n"
"Dawn\n"
"Thunder\n"
"Velocity\n"
"Phantom\n"
"Shadow\n"
"Prism\n"
"Nebula\n"
"Cascade\n"
"Titan\n"
"Nova\n"
"Zenith\n"
"Radiant\n"
"Obsidian\n"
"Amber\n"
"Cobalt\n"
"Violet\n"
"Arctic\n"
"Tempest\n"
"Serenity\n"
"Apex\n"
"Vortex\n";

static const char *nouns_content =
"Falcon\n"
"Porpoise\n"
"Astrolabe\n"
"Phoenix\n"
"Dragon\n"
"Raven\n"
"Tiger\n"
"Pegasus\n"
"Griffin\n"
"Sphinx\n"
"Compass\n"
"Anchor\n"
"Horizon\n"
"Summit\n"
"Forge\n"
"Anvil\n"
"Catalyst\n"
"Prism\n"
"Beacon\n"
"Citadel\n"
"Fortress\n"
"Harbor\n"
"Odyssey\n"
"Quest\n"
"Venture\n"
"Arsenal\n"
"Atlas\n"
"Eclipse\n"
"Comet\n"
"Pulsar\n"
"Nebula\n"
"Galaxy\n"
"Matrix\n"
"Nexus\n"
"Vertex\n";

typedef struct {
    char **words;
    int count;
} WordList;

void free_wordlist(WordList *wl) {
    if (wl && wl->words) {
        for (int i = 0; i < wl->count; i++) {
            free(wl->words[i]);
        }
        free(wl->words);
    }
}

int ensure_directory_exists(const char *path) {
    struct stat st = {0};
    if (stat(path, &st) == -1) {
        if (mkdir(path, 0755) == -1) {
            fprintf(stderr, "Error: Failed to create directory %s: %s\n", path, strerror(errno));
            return 0;
        }
    }
    return 1;
}

int ensure_file_exists(const char *path, const char *default_content) {
    FILE *f = fopen(path, "r");
    if (f) {
        fclose(f);
        return 1;
    }

    f = fopen(path, "w");
    if (!f) {
        fprintf(stderr, "Error: Failed to create file %s: %s\n", path, strerror(errno));
        return 0;
    }

    if (default_content) {
        fprintf(f, "%s", default_content);
    }
    fclose(f);
    return 1;
}

int load_words(const char *filepath, WordList *wl) {
    FILE *f = fopen(filepath, "r");
    if (!f) {
        fprintf(stderr, "Error: Cannot open file %s: %s\n", filepath, strerror(errno));
        return 0;
    }

    wl->words = malloc(sizeof(char *) * MAX_WORDS);
    if (!wl->words) {
        fprintf(stderr, "Error: Memory allocation failed\n");
        fclose(f);
        return 0;
    }

    wl->count = 0;
    char buffer[MAX_WORD_LEN];

    while (fgets(buffer, sizeof(buffer), f) && wl->count < MAX_WORDS) {
        // Remove trailing newline
        buffer[strcspn(buffer, "\r\n")] = 0;

        // Skip empty lines
        if (buffer[0] == '\0') continue;

        wl->words[wl->count] = strdup(buffer);
        if (!wl->words[wl->count]) {
            fprintf(stderr, "Error: Memory allocation failed\n");
            free_wordlist(wl);
            fclose(f);
            return 0;
        }
        wl->count++;
    }

    fclose(f);

    if (wl->count == 0) {
        fprintf(stderr, "Error: Word file %s is empty\n", filepath);
        free_wordlist(wl);
        return 0;
    }

    return 1;
}

int check_duplicate(const char *filepath, const char *codename) {
    FILE *f = fopen(filepath, "r");
    if (!f) {
        // If file doesn't exist, no duplicates
        return 0;
    }

    char buffer[MAX_WORD_LEN * 4];
    while (fgets(buffer, sizeof(buffer), f)) {
        buffer[strcspn(buffer, "\r\n")] = 0;
        if (strcmp(buffer, codename) == 0) {
            fclose(f);
            return 1;
        }
    }

    fclose(f);
    return 0;
}

int append_to_history(const char *filepath, const char *codename) {
    FILE *f = fopen(filepath, "a");
    if (!f) {
        fprintf(stderr, "Error: Cannot open history file %s: %s\n", filepath, strerror(errno));
        return 0;
    }

    fprintf(f, "%s\n", codename);
    fclose(f);
    return 1;
}

char *generate_codename(WordList *adjectives, WordList *nouns, int components) {
    char *codename = malloc(MAX_WORD_LEN * components);
    if (!codename) {
        fprintf(stderr, "Error: Memory allocation failed\n");
        return NULL;
    }

    codename[0] = '\0';

    if (components == 2) {
        // Adjective + Noun
        sprintf(codename, "%s%s",
                adjectives->words[rand() % adjectives->count],
                nouns->words[rand() % nouns->count]);
    } else if (components == 3) {
        // Adjective + Adjective + Noun
        sprintf(codename, "%s%s%s",
                adjectives->words[rand() % adjectives->count],
                adjectives->words[rand() % adjectives->count],
                nouns->words[rand() % nouns->count]);
    }

    return codename;
}

int main(int argc, char *argv[]) {
    int components = 2;

    // Parse command-line argument
    if (argc > 1) {
        components = atoi(argv[1]);
        if (components < 2 || components > 3) {
            fprintf(stderr, "Error: Components must be 2 or 3\n");
            return 1;
        }
    }

    // Seed random number generator
    srand(time(NULL) + getpid());

    // Get home directory
    const char *home = getenv("HOME");
    if (!home) {
        fprintf(stderr, "Error: Cannot determine home directory\n");
        return 1;
    }

    // Build paths
    char config_dir[1024];
    char adj_file[1024];
    char noun_file[1024];
    char history_file[1024];

    snprintf(config_dir, sizeof(config_dir), "%s%s", home, CONFIG_DIR);
    snprintf(adj_file, sizeof(adj_file), "%s/adjectives.txt", config_dir);
    snprintf(noun_file, sizeof(noun_file), "%s/nouns.txt", config_dir);
    snprintf(history_file, sizeof(history_file), "%s/generated.txt", config_dir);

    // Ensure directory and files exist
    if (!ensure_directory_exists(config_dir)) return 1;
    if (!ensure_file_exists(adj_file, adjectives_content)) return 1;
    if (!ensure_file_exists(noun_file, nouns_content)) return 1;
    if (!ensure_file_exists(history_file, NULL)) return 1;

    // Load words
    WordList adjectives = {0};
    WordList nouns = {0};

    if (!load_words(adj_file, &adjectives)) {
        return 1;
    }

    if (!load_words(noun_file, &nouns)) {
        free_wordlist(&adjectives);
        return 1;
    }

    // Generate unique codename
    char *codename = NULL;
    int attempts = 0;

    for (attempts = 0; attempts < MAX_RETRIES; attempts++) {
        free(codename);
        codename = generate_codename(&adjectives, &nouns, components);
        if (!codename) {
            free_wordlist(&adjectives);
            free_wordlist(&nouns);
            return 1;
        }

        if (!check_duplicate(history_file, codename)) {
            break;
        }
    }

    if (attempts == MAX_RETRIES) {
        fprintf(stderr, "Error: Failed to generate unique codename after %d attempts\n", MAX_RETRIES);
        free(codename);
        free_wordlist(&adjectives);
        free_wordlist(&nouns);
        return 1;
    }

    // Save to history
    if (!append_to_history(history_file, codename)) {
        free(codename);
        free_wordlist(&adjectives);
        free_wordlist(&nouns);
        return 1;
    }

    // Output codename
    printf("%s\n", codename);

    // Cleanup
    free(codename);
    free_wordlist(&adjectives);
    free_wordlist(&nouns);

    return 0;
}
