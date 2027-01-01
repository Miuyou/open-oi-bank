#include <bits/stdc++.h>
using namespace std;
int main()
{
    int x, y, z;
    cin >> x >> y >> z;
    bool a = x, b = y, c = z;
    int cnt = a + b + c;
    cout << cnt << ' ' << (cnt >= 2);
}
