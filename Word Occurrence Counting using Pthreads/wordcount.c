#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <pthread.h>

typedef struct
{
    char **words;
    int *counts;
    int size;
    int capacity;
    pthread_mutex_t lock;
} wordMap;

typedef struct
{
    char **text;
    int start;
    int end;
    wordMap *map;
} threadData;

// structure for sorting
typedef struct
{
    int count;
    char *word;
} wordEntry;

int compareFreq(const void *a, const void *b)
{
    wordEntry *wa = (wordEntry *)a;
    wordEntry *wb = (wordEntry *)b;
    return wb->count - wa->count; // descending order
}

void *countWords(void *arg)
{
    threadData *td = (threadData *)arg;
    for (int i = td->start; i < td->end; i++)
    {
        char *word = td->text[i];
        int found = 0;

        pthread_mutex_lock(&td->map->lock);
        for (int j = 0; j < td->map->size; j++)
        {
            if (strcmp(td->map->words[j], word) == 0)
            { // found word
                td->map->counts[j]++;
                found = 1;
                break;
            }
        }

        if (!found)
        { // new word
            if (td->map->size == td->map->capacity)
            { // needs more capacity
                td->map->capacity *= 2;

                char **newWords = realloc(td->map->words, td->map->capacity * sizeof(char *));
                if (!newWords)
                {
                    pthread_mutex_unlock(&td->map->lock);
                    return NULL;
                }

                int *newCounts = realloc(td->map->counts, td->map->capacity * sizeof(int));
                if (!newCounts)
                {
                    pthread_mutex_unlock(&td->map->lock);
                    return NULL;
                }

                td->map->words = newWords;
                td->map->counts = newCounts;
            }

            // add mew word
            td->map->words[td->map->size] = strdup(word);
            td->map->counts[td->map->size] = 1;
            td->map->size++;
        }
        pthread_mutex_unlock(&td->map->lock);
    }

    return NULL;
}

int main()
{
    // file reading part
    char fileName[100];
    printf("Enter your file name:");
    fgets(fileName, 100, stdin);
    fileName[strcspn(fileName, "\n")] = '\0';// removes trailing newline
    char fLine[100];
    size_t capacity = 100; // capacity for words array
    size_t wordCount = 0;  // number of words currently stored
    char **words = malloc(capacity * sizeof(char *));
    if (!words)
    {
        perror("malloc failed for words");
        return 1;
    }

    // read the text file
    FILE *fptr = fopen(fileName, "r");
    if (!fptr)
    {
        perror("Couldn't read the file");
        free(words);
        return 1;
    }

    while (fgets(fLine, sizeof(fLine), fptr))
    {
        // tokenize the line into words (splits by space, tab, newline)
        char *token = strtok(fLine, " \t\n");
        while (token != NULL)
        {
            char cleanWord[100];
            int j = 0;
            for (int i = 0; token[i] != '\0'; i++)
            {
                if (isalnum(token[i]))
                {
                    if (j < sizeof(cleanWord) - 1)
                    {
                        cleanWord[j++] = tolower(token[i]);
                    }
                }
            }
            cleanWord[j] = '\0';
            if (j > 0)
            {
                // resize array if needed
                if (wordCount >= capacity)
                {
                    capacity *= 2;
                    char **temp = realloc(words, capacity * sizeof(char *));
                    if (!temp)
                    {
                        perror("realloc failed");
                        // free previously allocated words
                        for (size_t i = 0; i < wordCount; i++)
                            free(words[i]);
                        free(words);
                        return 1;
                    }
                    words = temp;
                }
                // store the word
                words[wordCount++] = strdup(cleanWord);
            }
            token = strtok(NULL, " \t\n");
        }
    }

    fclose(fptr);

    // pthreading part
    wordMap wMap;

    wMap.capacity = capacity;
    wMap.size = 0;
    wMap.counts = malloc(sizeof(int) * wMap.capacity);
    wMap.words = malloc(sizeof(char *) * wMap.capacity);
    pthread_mutex_init(&wMap.lock, NULL);

    size_t numberOfThreads;
    printf("How many threads would you like to use?\n");
    scanf("%zu", &numberOfThreads);
    pthread_t threads[numberOfThreads];
    threadData tData[numberOfThreads];

    size_t sizeForEachThread = wordCount / numberOfThreads;

    for (int k = 0; k < numberOfThreads; k++)
    {
        tData[k].start = k * sizeForEachThread;
        tData[k].end = (k == numberOfThreads - 1) ? wordCount : tData[k].start + sizeForEachThread;
        tData[k].map = &wMap;
        tData[k].text = words;
        pthread_create(&threads[k], NULL, countWords, &tData[k]);
    }

    for (int k = 0; k < numberOfThreads; k++)
        pthread_join(threads[k], NULL);

    // part where  i show the data

    wordEntry *entries = malloc(sizeof(wordEntry) * wMap.size);
    if (!entries)
    {
        printf("memory allocation for entries failed.");
        // free memory
        for (size_t i = 0; i < wordCount; i++)
            free(words[i]);
        free(words);
        for (int i = 0; i < wMap.size; i++)
            free(wMap.words[i]);

        free(wMap.words);
        free(wMap.counts);
        pthread_mutex_destroy(&wMap.lock);
        return 1;
    }

    for (int i = 0; i < wMap.size; i++)
    {
        entries[i].word = wMap.words[i];
        entries[i].count = wMap.counts[i];
    }

    qsort(entries, wMap.size, sizeof(wordEntry), compareFreq); // sorts teh data

    // write the information in a text file
    FILE *out = fopen("result.txt", "w");
    for (int i = 0; i < wMap.size; i++)
    {
        fprintf(out, "%s : %d\n", entries[i].word, entries[i].count);
    }
    printf("The output is written in result.txt.\n");
    // free memory
    for (size_t i = 0; i < wordCount; i++)
        free(words[i]);
    free(words);
    for (int i = 0; i < wMap.size; i++)
        free(wMap.words[i]);
    free(wMap.words);
    free(wMap.counts);
    pthread_mutex_destroy(&wMap.lock);
    fclose(out);

    return 0;
}
