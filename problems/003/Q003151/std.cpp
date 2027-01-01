#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, m;
    cin >> n >> m;
    long long ans = 1 % m;
    for (int i = 3; i < n; ++i)
        ans = ans * i % m;
    cout << ans;
}
