#include <bits/stdc++.h>
using namespace std;
long long len[90];
char get(int n, long long k)
{
    if (n == 0)
        return 'A';
    if (n == 1)
        return 'B';
    if (k <= len[n - 1])
        return get(n - 1, k);
    if (k == len[n - 1] + 1)
        return 'C';
    return get(n - 2, k - len[n - 1] - 1);
}
int main()
{
    int n;
    long long k;
    cin >> n >> k;
    len[0] = len[1] = 1;
    for (int i = 2; i <= n; ++i)
        len[i] = len[i - 1] + len[i - 2] + 1;
    if (k > len[n])
        cout << "-";
    else
        cout << get(n, k);
}
