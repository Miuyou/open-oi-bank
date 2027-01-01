#include <bits/stdc++.h>
using namespace std;
int main()
{
    char a, b, c, d;
    cin >> a >> b >> c >> d;
    int x = a - 'A', y = b - '0';
    int u = c - 'A', v = d - '0';
    cout << abs(x - u) + abs(y - v);
}
