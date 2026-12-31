build_dir := "cmake-build-debug"

run: build
    ./{{build_dir}}/OneMoreTIme

build: configure
    cmake --build {{build_dir}}

configure:
    cmake -S . -B {{build_dir}} -DCMAKE_BUILD_TYPE=Debug

clean:
    cmake --build {{build_dir}} --target clean