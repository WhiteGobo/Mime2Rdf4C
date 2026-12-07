#include <stdlib.h>
#include <stdio.h>
#include <getopt.h>
#include <string.h>

#include "Mime2Rdf4C.h"

typedef struct s_FindSubjectContext {
	const char* phrase;
	bool found;
} FindSubjectContext;
static int parse_args(int argc, char *argv[]);
static bool test_ttl();
static bool check_prefix_in_parser(Mime2Rdf4C_ParserConfig*, const char* label, const char* iri);
static size_t number_prefixes(Mime2Rdf4C_ParserConfig*);

static int8_t find_subject(
                const char* subject, uint8_t subject_type,
                const char* predicate,
                const char* object, const char* object_suffix,
                uint8_t object_type,
                const char* graphid, uint8_t graph_type,
                void* user);

int main(int argc, char *argv[]){
	int err;
	err = parse_args(argc, argv);
	if(err != 0){
		exit(EXIT_FAILURE);
	}
	exit(EXIT_SUCCESS);
}


static bool test_ttl(){
	bool found = false;
	fprintf(stderr, "test_rifps1\n");
	int err = 0;
	char* tmp = NULL;

	Mime2Rdf4C_ParserConfig* parser = Mime2Rdf4C_get_parser_from_ext("ttl");

	if(parser == NULL){
		fprintf(stderr, "Failed to get parser from ext ttl\n");
		return false;
	}
	err = Mime2Rdf4C_set_baseiri(parser, "http://example.com/");
	if(err != 0){
		fprintf(stderr, "Failed to set baseiri\n");
		return false;
	}
	FindSubjectContext cntxt = {
		.phrase = "http://example.com/A",
		.found = false,
	};
	err = Mime2Rdf4C_parse(
			"<A> <http://example.com/prop> \"1\" .",
			find_subject, &cntxt, parser);
	free_Mime2Rdf4CParserConfig(parser);
	if(err != 0){
		fprintf(stderr, "parsing returned failure\n");
		return false;
	}
	if(cntxt.found){
		return true;
	} else {
		fprintf(stderr, "Failed to find expected subject\n");
		return false;
	}
}




static struct option parse_options[] = {
	{"test-ttl", no_argument, NULL, '0'},
        {NULL, 0, NULL, 0}
};

static int parse_args(int argc, char *argv[]){
	int err = 0;
	int c = 0;
	int option_index;
	const char* tmp;
	while(c != -1){
		c = getopt_long(argc, argv, "",
				parse_options, &option_index);
		switch(c){
			case -1: //end of arguments
				break;
			case '0':
				if(!test_ttl()){
					err = 1;
				}
				break;
			default:
				fprintf(stderr, "unrecognized argument\n");
				err = 1;
				break;
		}
	}
	return err;
}


static int8_t find_subject(
                const char* subject, uint8_t subject_type,
                const char* predicate,
                const char* object, const char* object_suffix,
                uint8_t object_type,
                const char* graphid, uint8_t graph_type,
                void* user)
{
	FindSubjectContext *qq = (FindSubjectContext*) user;
	fprintf(stderr, "Found subject: %s\n", subject);
	if(0 == strcmp(subject, qq->phrase)){
		qq->found = true;
	}
	return 0;
}

