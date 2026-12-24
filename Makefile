all: window-ignore-alpha.so

window-ignore-alpha.so: main.cpp
	g++ -std=c++23 -O2 -shared -fPIC $< -o $@ $(shell pkg-config --cflags --libs hyprland)

clean:
	rm -f window-ignore-alpha.so
