#include <bits/stdc++.h>
using namespace std;
int a[500005];

int blend(int x, int y)
{
    return (x + y + 1) / 2;
}
int turn(int n)
{
    int m = 0;
    for (int i = 1; i + 1 <= n; i += 2)
    {
        ++m;
        a[m] = blend(a[i], a[i + 1]);
    }
    if (n % 2 == 1)
        a[++m] = a[n];
    return m;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    while (n > 1)
        n = turn(n);
    cout << a[1];
}
