#include <bits/stdc++.h>
using namespace std;
const int N = 130;
int a[N], b[N];
int main()
{
    int n, rounds = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    while (*min_element(a + 1, a + n + 1) != *max_element(a + 1, a + n + 1))
    {
        a[0] = a[n];
        for (int i = 1; i <= n; ++i)
            b[i] = (a[i - 1] + a[i] + 1) / 2;
        for (int i = 1; i <= n; ++i)
            a[i] = b[i];
        ++rounds;
    }
    cout << rounds << ' ' << a[1];
}
