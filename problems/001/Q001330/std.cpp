#include <bits/stdc++.h>
using namespace std;
int box[200005];

void divide(int a, int b, int *q, int *r)
{
    if (q)
        *q = a / b;
    if (r)
        *r = a % b;
}
int main()
{
    int n, m;
    cin >> n >> m;
    while (m--)
    {
        int a, b, i, j;
        cin >> a >> b >> i >> j;
        divide(a, b, i ? box + i : nullptr, j ? box + j : nullptr);
    }
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1)
            cout << ' ';
        cout << box[i];
    }
}
