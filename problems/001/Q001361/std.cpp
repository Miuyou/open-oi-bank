#include <bits/stdc++.h>
using namespace std;
int main()
{
    int a, b, c, d;
    cin >> a >> b >> c >> d;
    int x = max(a, d), y = max(b, c);
    cout << min(x, y) << ' ' << (x == y ? 2 : 1);
}
