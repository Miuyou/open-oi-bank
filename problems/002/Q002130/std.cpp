#include <bits/stdc++.h>
using namespace std;
const int N = 1000010;
int p[N];
bool seen[4 * N], used[N];
int main()
{
    int n;
    cin >> n;
    int b = n & -n, x = 0;
    for (int i = 2; i <= n; ++i)
    {
        int d;
        scanf("%d", &d);
        p[i] = p[i - 1] ^ d;
    }
    for (int i = 1; i <= n; ++i)
    {
        int y = p[i] / b;
        if (!seen[y])
            x ^= y, seen[y] = true;
    }
    for (int i = 0; i < n / b; ++i)
        x ^= i;
    x *= b;
    for (int i = 1; i <= n; ++i)
    {
        int y = p[i] ^ x;
        if (y >= n || used[y])
        {
            cout << "0 -1";
            return 0;
        }
        used[y] = true;
    }
    cout << b << " " << x;
}
