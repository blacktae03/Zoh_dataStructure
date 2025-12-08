#include <iostream>
#include <ctime>

using namespace std ;


string currentDateTime() {
    time_t t = time(nullptr);
    tm* now = localtime(&t);

    char buffer[128];
    strftime(buffer, sizeof(buffer), "%m-%d-%Y %X", now); // 시간 -> 문자열 포매팅 함수. 서식문자 종류가 다양함. printf의 서식문자와는 다른 의미를 가짐.
    return buffer;
}

int main() {
    cout << "Current Time and Date: " << currentDateTime() << endl;

    return 0;
}
