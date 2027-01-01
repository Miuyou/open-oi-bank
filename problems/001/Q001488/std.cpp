#include <bits/stdc++.h>
using namespace std;
const int inf = 1000000;
string a, b;
int solve(int i, int j, int n)
{
    if (a.compare(i, n, b, j, n) == 0)
        return 0;
    if (n % 2)
        return inf;
    int h = n / 2;
    int x = solve(i, j, h) + solve(i + h, j + h, h);
    int y = solve(i, j + h, h) + solve(i + h, j, h) + 1;
    return min({x, y, inf});
}
int main()
{
    cin >> a >> b;
    int ans = solve(0, 0, a.size());
    cout << (ans == inf ? -1 : ans);
}
