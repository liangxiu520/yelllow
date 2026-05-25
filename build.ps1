$env:PATH = "C:\MinGW\MinGW\bin;" + $env:PATH

$FTXUI_SRC = "build/ftxui-src/src/ftxui"
$INCLUDE = "-Ibuild/ftxui-src/include"

$screen_sources = @(
    "screen/box.cpp",
    "screen/color.cpp",
    "screen/color_info.cpp",
    "screen/screen.cpp",
    "screen/string.cpp",
    "screen/terminal.cpp"
)

$dom_sources = @(
    "dom/blink.cpp",
    "dom/bold.cpp",
    "dom/border.cpp",
    "dom/box_helper.cpp",
    "dom/canvas.cpp",
    "dom/clear_under.cpp",
    "dom/color.cpp",
    "dom/composite_decorator.cpp",
    "dom/dbox.cpp",
    "dom/dim.cpp",
    "dom/flex.cpp",
    "dom/flexbox.cpp",
    "dom/flexbox_config.cpp",
    "dom/flexbox_helper.cpp",
    "dom/focus.cpp",
    "dom/frame.cpp",
    "dom/gauge.cpp",
    "dom/graph.cpp",
    "dom/gridbox.cpp",
    "dom/hbox.cpp",
    "dom/inverted.cpp",
    "dom/node.cpp",
    "dom/node_decorator.cpp",
    "dom/paragraph.cpp",
    "dom/reflect.cpp",
    "dom/scroll_indicator.cpp",
    "dom/separator.cpp",
    "dom/size.cpp",
    "dom/spinner.cpp",
    "dom/table.cpp",
    "dom/text.cpp",
    "dom/underlined.cpp",
    "dom/util.cpp",
    "dom/vbox.cpp"
)

$component_sources = @(
    "component/button.cpp",
    "component/catch_event.cpp",
    "component/checkbox.cpp",
    "component/collapsible.cpp",
    "component/component.cpp",
    "component/container.cpp",
    "component/dropdown.cpp",
    "component/event.cpp",
    "component/input.cpp",
    "component/maybe.cpp",
    "component/menu.cpp",
    "component/radiobox.cpp",
    "component/renderer.cpp",
    "component/resizable_split.cpp",
    "component/screen_interactive.cpp",
    "component/slider.cpp",
    "component/terminal_input_parser.cpp",
    "component/toggle.cpp"
)

$objects = @()

Write-Host "Compiling screen library..."
foreach ($src in $screen_sources) {
    $obj = "build/" + ($src -replace '/', '_') -replace '\.cpp$', '.o'
    Write-Host "  $src -> $obj"
    g++ -std=c++14 $INCLUDE -c "$FTXUI_SRC/$src" -o $obj
    $objects += $obj
}

Write-Host "Compiling dom library..."
foreach ($src in $dom_sources) {
    $obj = "build/" + ($src -replace '/', '_') -replace '\.cpp$', '.o'
    Write-Host "  $src -> $obj"
    g++ -std=c++14 $INCLUDE -c "$FTXUI_SRC/$src" -o $obj
    $objects += $obj
}

Write-Host "Compiling component library..."
foreach ($src in $component_sources) {
    $obj = "build/" + ($src -replace '/', '_') -replace '\.cpp$', '.o'
    Write-Host "  $src -> $obj"
    g++ -std=c++14 $INCLUDE -c "$FTXUI_SRC/$src" -o $obj
    $objects += $obj
}

Write-Host "Compiling calculator..."
g++ -std=c++14 $INCLUDE -c src/main.cpp -o build/main.o

Write-Host "Linking..."
$obj_list = $objects -join " "
g++ build/main.o $obj_list -o calculator.exe -static

Write-Host "Done!"