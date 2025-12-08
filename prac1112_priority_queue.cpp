#include <iostream>       // std::cout
#include <queue>          // std::priority_queue
#include <bits/stdc++.h>

int main ()
{
  std::priority_queue<int> mypq;

  mypq.push(80);
  mypq.push(17);
  mypq.push(60);
  mypq.push(5);
  mypq.push(44);
  mypq.push(50);

  std::cout << "Popping out elements...";
  while (!mypq.empty())
  {
     std::cout << ' ' << mypq.top();
     mypq.pop();
  }
  std::cout << '\n';

  return 0;
}