#define DS_IO_IMPLEMENTATION
#define DS_AP_IMPLEMENTATION

#include "ds.h"

int main(int argc, char **argv) {

    char *filename = NULL;
    char *buffer = NULL;

    int result = 0;
    ds_argparse_parser parser = {0};
    ds_argparse_parser_init(&parser, "json-c", "json parser in c", "0.1");

    if (ds_argparse_add_argument(&parser, (ds_argparse_options) {
        .short_name = 'i',
        .long_name = "input",
        .description = "the input file",
        .type = ARGUMENT_TYPE_POSITIONAL,
        .required = 0,
    }) != 0) {
        DS_LOG_ERROR("Could not add argument `input`");
        return_defer(1);
    }

    if (ds_argparse_parse(&parser, argc, argv) != 0) {
        DS_LOG_ERROR("Could not parse arguments");
        return_defer(1);
    }

    filename = ds_argparse_get_value(&parser, "input");
    ds_io_read_file(filename, &buffer);


defer:
    ds_argparse_parser_free(&parser);
    return result;
}