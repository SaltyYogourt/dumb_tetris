#include <SDL3/SDL_log.h> 
#include <SDL3/SDL_iostream.h>
#include <SDL3/SDL_stdinc.h>
#include "config.h"
#define BUF_SIZE 512

char *trim(char *src){
    if(SDL_strlen(src) == 0) return src;
    char *end;

    while(SDL_isspace((unsigned char)*src)){
        src++;
    }

    end = src + SDL_strlen(src) - 1;

    while(SDL_isspace((unsigned char)*end)){
        end--;
    }

    *(end+1) = 0;
    return src;
}

int read_config(){
    SDL_IOStream *config_stream = SDL_IOFromFile("config.ini", "a+");
    void *config_file = SDL_LoadFile_IO(config_stream, NULL, true);
    if(!config_file){
        //ERROR HANDLE HERE
        return 1;
    }

    //char buf[BUF_SIZE];

    ConfigHeader headers[8];
    int header_ptr = -1;
    int header_kv_ptr = 0;
    while(1){
        
        if(*trim(config_file) == '['){
#define CUR_HEADER headers[header_ptr]
            char *header_start = config_file;
            char *header_end = SDL_strchr(config_file, ']');
            if(!header_end){
                //TODO: ERROR HANDLE HERE
                return 1;
            }
            config_file = header_end+1;
            header_start = trim(header_start);
            header_ptr++;
            header_start++;
            *header_end = 0;
            //SDL_Log("header: %s", header_start);
            CUR_HEADER.header_name = SDL_strdup(header_start);
            header_kv_ptr = 0;
        }

        char *newline = SDL_strchr(config_file, '\n');
        if(newline){
            *newline = 0; 
        }
        
        char *first_char = trim(config_file);
        SDL_Log("%c", *first_char);
        if(*first_char == '['){
            first_char++;
            char *end = SDL_strchr(first_char, ']');
            if(!end) {
                //ERROR HANDLE HERE
                return 1;
            }
            *end = 0;
            char *section = trim(first_char);
            SDL_Log("section: %s", section);            
        }

        char *val = SDL_strchr(config_file, '=');
        char *key = config_file;

        if(val){
            *val = 0;
            val++;
            val = trim(val);
            key = trim(key);
            //SDL_Log("key: %s, val: %s", key,val);

            CUR_HEADER.kv_pairs[header_kv_ptr].key = SDL_strdup(key);
            CUR_HEADER.kv_pairs[header_kv_ptr].val = SDL_strdup(val);
            header_kv_ptr++;
        }
        if(!newline || *(newline+1) == 0) break;
        config_file = newline+1;
        //handling files with no EOF. because I guess we should support bad text editors that have no terminating newline at EOF...
    }

    ConfigHeader *testone = &headers[0];
    ConfigHeader *testtwo = &headers[1];
    SDL_Log("==HEADER TEST==\n%s: %s | %s: %s", testone->kv_pairs->key, testone->kv_pairs->val, testtwo->kv_pairs->key, testtwo->kv_pairs->val);
    return 0;
}

int main(){
    SDL_Log("%d", read_config());
}
