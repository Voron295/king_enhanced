# Вшивает файл в exe массивом байт: на всех ОС одинаково, без ресурсов Windows.
# Массив перегенерируется при конфигурации, если исходный файл изменился.
function(king_embed_file target input symbol)
    set(output "${CMAKE_BINARY_DIR}/generated/${symbol}.cpp")
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${input}")
    file(READ "${input}" hex HEX)
    string(LENGTH "${hex}" hexLength)
    math(EXPR size "${hexLength} / 2")
    # По 32 байта на строку: одна строка на весь файл упирается в лимиты компилятора
    string(REGEX REPLACE "([0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f])" "\\1\n" hex "${hex}")
    string(REGEX REPLACE "([0-9a-f][0-9a-f])" "0x\\1," bytes "${hex}")
    file(WRITE "${output}.tmp"
        "#include <cstdint>\n\nextern const uint8_t ${symbol}[];\nextern const uint32_t ${symbol}Size;\n\n"
        "alignas(4) const uint8_t ${symbol}[] = {\n${bytes}};\nconst uint32_t ${symbol}Size = ${size};\n")
    file(COPY_FILE "${output}.tmp" "${output}" ONLY_IF_DIFFERENT)
    target_sources(${target} PRIVATE "${output}")
endfunction()

# Вшивает все файлы каталога по маске таблицей EmbeddedFile (core/EmbeddedFile.h)
# с именем symbol и числом записей symbolCount; подкаталоги входят, имя - путь от
# каталога. Новый файл подхватывается при конфигурации, правка существующего
# перезапускает её сама
function(king_embed_directory target directory pattern symbol)
    set(output "${CMAKE_BINARY_DIR}/generated/${symbol}.cpp")
    file(GLOB_RECURSE files "${directory}/${pattern}")
    list(SORT files)
    set(arrays "")
    set(entries "")
    set(index 0)
    foreach(input ${files})
        set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${input}")
        file(RELATIVE_PATH name "${directory}" "${input}")
        file(READ "${input}" hex HEX)
        string(LENGTH "${hex}" hexLength)
        math(EXPR size "${hexLength} / 2")
        string(REGEX REPLACE "([0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f])" "\\1\n" hex "${hex}")
        string(REGEX REPLACE "([0-9a-f][0-9a-f])" "0x\\1," bytes "${hex}")
        string(APPEND arrays "alignas(4) const uint8 kData${index}[] = {\n${bytes}0x00};\n")
        string(APPEND entries "    {\"${name}\", kData${index}, ${size}},\n")
        math(EXPR index "${index} + 1")
    endforeach()
    file(WRITE "${output}.tmp"
        "#include \"core/EmbeddedFile.h\"\n\nnamespace {\n\n${arrays}\n} // namespace\n\n"
        "extern const EmbeddedFile ${symbol}[];\nextern const uint32 ${symbol}Count;\n\n"
        "const EmbeddedFile ${symbol}[] = {\n${entries}};\nconst uint32 ${symbol}Count = ${index};\n")
    file(COPY_FILE "${output}.tmp" "${output}" ONLY_IF_DIFFERENT)
    target_sources(${target} PRIVATE "${output}")
endfunction()
