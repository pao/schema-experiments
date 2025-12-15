#include <filesystem>
#include <fstream>
#include <iostream>
// #include <string>

#include "jsoncons/json.hpp"
#include "jsoncons_ext/jsonpath/jsonpath.hpp"
// #include "jsoncons_ext/jsonschema/jsonschema.hpp"

int main()
{
    namespace jsonpath = jsoncons::jsonpath;
    // namespace jsonschema = jsoncons::jsonschema;

    std::ifstream schema_source{"../schema.json"};
    jsoncons::ojson schema_raw{};
    schema_source >> schema_raw;
    // jsonschema::json_schema<jsoncons::ojson> schema = jsonschema::make_json_schema(schema_raw);

    // std::ifstream other_source{"validation-check.json"};
    // jsoncons::json validation_check{};
    // other_source >> validation_check;

    // jsoncons::json_decoder<jsoncons::ojson> decoder;
    // schema.validate(validation_check, decoder);

    // //fmt::print("{}\n", jsoncons::pretty_print(ret).);
    // std::cout << jsoncons::pretty_print(decoder.get_result()) << '\n';

    // jsoncons::ojson data = jsoncons::ojson::parse("{}");

    // auto reporter = [](const std::string &keyword,
    //                    const jsoncons::ojson &schema,
    //                    const jsoncons::uri & /*schema_location*/,
    //                    const jsoncons::ojson & /*instance*/,
    //                    const jsoncons::jsonpointer::json_pointer &instance_location) -> jsonschema::walk_result
    // {
    //     if (keyword == "type")
    //     {
    //         assert(schema.is_object());
    //         auto it = schema.find("type");
    //         if (it != schema.object_range().end())
    //         {
    //             std::cout << instance_location.string() << ": " << it->value() << "\n";
    //         }
    //     }
    //     return jsonschema::walk_result::advance;
    // };

    // schema_raw.walk(data, reporter);

    auto items = jsonpath::json_query(schema_raw, "$.properties");
    // std::cout << jsoncons::pretty_print(items) << '\n';

    std::ofstream model{"model.hpp"};
    model << R"(
#include <string>

struct props {
)";

    for (const auto &val : items.array_range())
    {
        for (const auto &[key, value] : val.object_range())
        {
            std::cout << key << " => " << value << '\n';
            auto val_type = value.get_value_or<std::string>("type", "");
            if(val_type == "string") {
               model << "  std::string " << key << ";\n"; 
            }
            if(val_type == "number") {
                model << "  double " << key << ";\n";
            }
        }
    }

    model << "};";

    // for (const auto &[key, value] : items.object_range())
    // {
    //     std::cout << key << " => " << value << '\n';
    // }
    return 0;
}