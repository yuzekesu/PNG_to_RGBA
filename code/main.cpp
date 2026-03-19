#include "PNG.h"
#include <Windows.h>
#include <fstream>
#include <vector>

void Convert(LPSTR lpCmdLine);

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
	if (lpCmdLine[0] == '\0') {
		MessageBoxA(NULL, "drag .png onto the executable file to convert it to .rgba file.", NULL, NULL);
	}
	else {
		try {
			Convert(lpCmdLine);
		}
		catch (std::exception e) {
			MessageBoxA(NULL, e.what(), NULL, NULL);
		}
	}
	return 0;
}

void Convert(LPSTR lpCmdLine) {
	// 1. remove the quotes
	std::vector<wchar_t> path_file;
	for (int i = 0; lpCmdLine[i] != '\0'; i++) {
		wchar_t c = lpCmdLine[i];
		if (c != '"') {
			path_file.push_back(c);
		}
	}
	path_file.push_back('\0');
	// 2. replace the ".png" to ".rgba"
	std::vector<wchar_t> path_output = path_file;
	auto iterator = path_output.end() - 3 - 1;
	path_output.erase(iterator, path_output.end());
	path_output.push_back('r');
	path_output.push_back('g');
	path_output.push_back('b');
	path_output.push_back('a');
	path_output.push_back('\0');
	// 3. read the ".png"
	PNG png(path_file.data());
	// 4. define the header
	struct Header {
		unsigned int m_width;
		unsigned int m_height;
	};
	// 5. prepare for the writing
	Header	header = { png.m_width, png.m_height };
	char* header_pointer = reinterpret_cast<char*>(&header);
	size_t	header_size = sizeof(Header);
	char* data_pointer = reinterpret_cast<char*>(png.m_rgba.data());
	size_t	data_size = png.m_rgba.size();
	// 6. start writing
	std::ofstream file(path_output.data(), std::ios::binary);
	file.write(header_pointer, header_size);
	file.write(data_pointer, data_size);
	file.close();
}