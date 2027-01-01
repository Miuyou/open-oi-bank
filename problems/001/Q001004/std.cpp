#include <bits/stdc++.h>
using namespace std;
int main()
{
    char t;
    int x, y;
    cin >> t >> x >> y;
    int h = t == 'L' ? y : x;
    int l = t == 'L' ? x : y;
    cout << (h >= 128 ? h - 256 : h) * 256 + l;
}
