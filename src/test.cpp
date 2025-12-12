#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip>


// Include GLFW
#include <glad/glad.h>
#include <GLFW/glfw3.h>

using namespace std;
#define HEX_TO_INT(c) ((c >= '0' && c <= '9') ? (c - '0') : ((c >= 'A' && c <= 'F') ? (c - 'A' + 10) : ((c >= 'a' && c <= 'f') ? (c - 'a' + 10) : -1)))

int main(const int argc, const char* argv[]) {
  // filename is arg 1
  string window_title = "";
  if (argc < 2) {
    cerr << "Usage: " << argv[0] << " <filename>" << endl;
    return 1;
  }
  const char* filename = argv[1];
  ifstream t;
  t.open(filename);
  // store into vector of hex values
  vector<unsigned char> buffer((istreambuf_iterator<char>(t)), istreambuf_iterator<char>());
  while (t.good()){
    char c = t.get();
    buffer.push_back(c);
  }
  // print title
  cout << "Title is ";
  for (size_t i = 0x134; i <= 0x143 && i < buffer.size(); i++) {
    cout << buffer[i];
    window_title += buffer[i];
  }
  cout << endl;
  // print manufacturer code
  cout << "Manufacturer code is ";
  for (size_t i = 0x13F; i <= 0x142 && i < buffer.size(); i++) {
    cout << buffer[i];
  }
  cout << endl;
  // print rom size
  cout << "ROM size is " << (32  * (1 << buffer[0x148])) << " KiB" << endl;
  // print ram size
  cout << "RAM size is ";
  switch (buffer[0x149]) {
    case 0x00:
      cout << "0 KiB" << endl;
      break;
    case 0x01:
      cout << "unused" << endl;
      break;
    case 0x02:
      cout << "8 KiB" << endl;
      break;
    case 0x03:
      cout << "32 KiB" << endl;
      break;
    case 0x04:
      cout << "128 KiB" << endl;
      break;
    case 0x05:
      cout << "64 KiB" << endl;
      break;
    default:
      cout << "unknown" << endl;
      break;
  }
  // destination type
  cout << "Destination type is ";
  if (buffer[0x14A] == 0x00) {
    cout << "Japanese" << endl;
    window_title.append(" (JP)");
  } else {
    cout << "Non-Japanese" << endl;
    window_title.append(" (Non-JP)");
  }
  t.close();
  // Initialise GLFW
  if (!glfwInit()) {
    cerr << "Failed to initialise GLFW" << endl;
    return -1;
  }
  GLFWwindow* window = glfwCreateWindow(640, 480, window_title.c_str(), NULL, NULL);
  if (!window) {
    cerr << "Failed to open GLFW window" << endl;
    glfwTerminate();
    return -1;
  }
  glfwMakeContextCurrent(window);
  gladLoadGL();
  while (!glfwWindowShouldClose(window)) {
    glClear(GL_COLOR_BUFFER_BIT);
    glfwSwapBuffers(window);
    glfwPollEvents();
  }
  glfwTerminate();
  glfwDestroyWindow(window);
  return 0;
}
