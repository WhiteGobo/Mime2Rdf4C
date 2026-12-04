#include <stdlib.h>
#include <stdio.h>
#include <getopt.h>
#include <string.h>

#include "Mime2Rdf4C.h"

static int parse_args(int argc, char *argv[]);
static bool test_rifps1();
static bool test_rifps2();
static bool check_prefix_in_parser(Mime2Rdf4C_ParserConfig*, const char* label, const char* iri);
static size_t number_prefixes(Mime2Rdf4C_ParserConfig*);

static int8_t ignore_triple(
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


static bool test_rifps1(){
	fprintf(stderr, "test_rifps1\n");
	int err = 0;
	char* tmp = NULL;

	Mime2Rdf4C_ParserConfig* parser = Mime2Rdf4C_get_parser_from_ext("rifps");

	if(parser == NULL){
		fprintf(stderr, "Failed to get parser from ext rifps\n");
		return false;
	}
	err = Mime2Rdf4C_set_prefix(parser, "ex", "http://example.org/example#");
	err = Mime2Rdf4C_set_prefix(parser, "ex", "http://example.org/example#");
	if(err != 0){
		fprintf(stderr, "set_prefix return failure\n");
		return false;
	}
	if(!check_prefix_in_parser(parser, "ex", "http://example.org/example#")){
		fprintf(stderr, "checl prefix in rifps parser return failure\n");
		return false;
	}
	if(1 != number_prefixes(parser)){
		fprintf(stderr, "wrong number of prefixes in parser\n");
		return false;
	}
	free_Mime2Rdf4CParserConfig(parser);
	return true;
}

static bool test_rifps2(){
	fprintf(stderr, "test_rifps2\n");
	int err = 0;
	char* tmp = NULL;

	Mime2Rdf4C_ParserConfig* parser = Mime2Rdf4C_get_parser_from_ext("rifps");

	err = Mime2Rdf4C_parse(
			"Document(Prefix(ex <http://example.org/example#>))",
			ignore_triple, NULL, parser);
	if(err != 0){
		fprintf(stderr, "Parsing of input failed\n");
		return false;
	}

	if(parser == NULL){
		fprintf(stderr, "Failed to get parser from ext rifps\n");
		return false;
	}
	//err = Mime2Rdf4C_set_prefix(parser, "ex", "http://example.org/example#");
	if(err != 0){
		fprintf(stderr, "set_prefix return failure\n");
		return false;
	}
	if(!check_prefix_in_parser(parser, "ex", "http://example.org/example#")){
		fprintf(stderr, "checl prefix in rifps parser return failure\n");
		return false;
	}
	if(1 != number_prefixes(parser)){
		fprintf(stderr, "wrong number of prefixes in parser\n");
		return false;
	}
	free_Mime2Rdf4CParserConfig(parser);
	return true;
}



static struct option parse_options[] = {
	{"test-rifps1", no_argument, NULL, '0'},
	{"test-rifps2", no_argument, NULL, '1'},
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
				if(!test_rifps1()){
					err = 1;
				}
				break;
			case '1':
				if(!test_rifps2()){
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

struct s_Context_iter_check_prefix {
	const char* label;
	const char* iri;
	bool found;
};

static bool iter_check_prefix(const char*, const char*, void*);
static bool check_prefix_in_parser(Mime2Rdf4C_ParserConfig* cnfg, const char* label, const char* iri){
	struct s_Context_iter_check_prefix cntxt ={
		.label = label,
		.iri = iri,
		.found = false,
	};
	Mime2Rdf4C_iterate_over_prefixes(cnfg, iter_check_prefix, &cntxt);
	return cntxt.found;
}
static bool iter_check_prefix(const char* label, const char* iri, void* user){
	struct s_Context_iter_check_prefix *cntxt = user;
	fprintf(stderr, "check %s:%s\n", label, iri);
	if(0 != strcmp(label, cntxt->label)){
		return true;
	}
	if(0 != strcmp(iri, cntxt->iri)){
		return true;
	}
	cntxt->found = true;
	return true;
}

static bool iter_number_prefixes(const char*, const char*, void*);
static size_t number_prefixes(Mime2Rdf4C_ParserConfig* parser){
	size_t number = 0;
	Mime2Rdf4C_iterate_over_prefixes(parser, iter_number_prefixes, &number);
	fprintf(stderr, "number prefixes %d\n", number);
	return number;
}
static bool iter_number_prefixes(const char*, const char*, void* user){
	size_t *number = user;
	*number = *number + 1;
	return true;
}

static int8_t ignore_triple(
                const char* subject, uint8_t subject_type,
                const char* predicate,
                const char* object, const char* object_suffix,
                uint8_t object_type,
                const char* graphid, uint8_t graph_type,
                void* user)
{return 0;}

