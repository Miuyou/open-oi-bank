#include <bits/stdc++.h>
using namespace std;
int x[5];

int win(int i, int j, int t)
{
    int a = abs(x[i] - t), b = abs(x[j] - t);
    if (a == b)
        return min(i, j);
    return a < b ? i : j;
}
int main()
{
    int p, q, r;
    for (int i = 1; i <= 4; ++i)
        cin >> x[i];
    cin >> p >> q >> r;
    cout << win(win(1, 2, p), win(3, 4, q), r);
}
