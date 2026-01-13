#include "rntuple_reader/FieldBinder.h"
#include "rntuple_reader/Options.h"
#include "rntuple_reader/RowPrinter.h"

#include <ROOT/RNTupleReader.hxx>

#include <cstdlib>
#include <iostream>
#include <memory>

using namespace rntuple_reader;

int main(int argc, char** argv) {
    Options opts = OptionParser::FromArgs(argc, argv);

    auto reader = ROOT::RNTupleReader::Open(opts.ntuple_name, opts.input_path);
    if (!reader) {
        std::cerr << "Failed to open ntuple '" << opts.ntuple_name << "' from " << opts.input_path
                  << "\n";
        return EXIT_FAILURE;
    }

    auto entry = reader->CreateEntry();
    FieldBinder binder(*reader, *entry);
    auto bindings = binder.BindSupported();

    RowPrinter printer(std::move(reader), std::move(entry), opts, std::move(bindings));
    if (!printer.PrintEntry(opts.entry_index)) {
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
