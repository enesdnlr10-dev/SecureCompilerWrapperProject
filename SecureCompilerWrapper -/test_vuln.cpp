#include <cstring>
int main() {
  char buf[10];
  gets(buf);
  strcpy(buf, "test");
  return 0;
}
