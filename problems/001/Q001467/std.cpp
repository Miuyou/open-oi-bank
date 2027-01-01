#include <bits/stdc++.h>
using namespace std;
char pos[65];
void solve(int n, long long k, char x, char y, char z)
{
    if (!n)
        return;
    long long mid = 1LL << (n - 1);
    if (k < mid)
    {
        pos[n] = x;
        solve(n - 1, k, x, z, y);
    }
    else
    {
        pos[n] = y;
        solve(n - 1, k - mid, z, y, x);
    }
}
int main()
{
    int n;
    long long k;
    cin >> n >> k;
    solve(n, k, 'A', 'C', 'B');
    cout << pos + 1;
}
