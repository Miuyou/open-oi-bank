#include <bits/stdc++.h>
using namespace std;
const int N = 1000010;
int p[N];
bool used[N];
int main()
{
    int n, x = 1;
    cin >> n;
    for (int i = 2; i <= n; ++i)
    {
        int d;
        scanf("%d", &d);
        p[i] = p[i - 1] ^ d;
        x ^= p[i] ^ i;
    }
    for (int i = 1; i <= n; ++i)
    {
        p[i] ^= x;
        if (p[i] < 1 || p[i] > n || used[p[i]])
        {
            cout << -1;
            return 0;
        }
        used[p[i]] = true;
    }
    for (int i = 1; i <= n; ++i)
        printf("%d%c", p[i], i == n ? '\n' : ' ');
}
