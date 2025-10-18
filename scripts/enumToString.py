#!/usr/bin/env python3
import argparse


def parse_hpp_file(file_path):
    with open(file_path, 'r') as file:
        lines = file.readlines()

    enum_dict = {}

    for line in lines:
        line = line.strip()
        if line.startswith('enum '):
            enum_name = line.split()[1]
            enum_dict[enum_name] = []
        elif line and not line.startswith('//') and not line.startswith('}') and enum_dict:
            value = line.split('=')[0].strip().rstrip(',')
            enum_dict[enum_name].append(value)

    return enum_dict


def generate_enum_to_string(enum_dict):
    result = []
    result.append("// Auto-generated enum to string conversion functions")
    result.append("#include \"../../src/enums.hpp\"")
    for enum_name, values in enum_dict.items():
        result.append(f"const char* {enum_name}ToString({enum_name} value) {{")
        result.append("    switch(value) {")
        for value in values:
            result.append(f"        case {value}: return \"{value}\";")
        result.append("        default: return \"Unknown\";")
        result.append("    }")
        result.append("}")
        result.append("")
    return "\n".join(result)

def main():
    print("Generating enum to string conversion functions...")
    parser = argparse.ArgumentParser(description='Generate enum to string conversion functions.')
    parser.add_argument('-i', '--input', help='Input .hpp file containing enum definitions')
    parser.add_argument('-o', '--output', help='Output .cpp file to write the generated functions')

    args = parser.parse_args()

    enum_dict = parse_hpp_file(args.input)
    enum_to_string_code = generate_enum_to_string(enum_dict)
    with open(args.output, 'w') as output_file:
        output_file.write(enum_to_string_code)

if __name__ == "__main__":
    main()