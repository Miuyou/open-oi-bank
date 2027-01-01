#include <bits/stdc++.h>
using namespace std;
int main()
{
    int t, v, r, k, m;
    cin >> t >> v >> r >> k >> m;
    if ((r || v >= k) && t <= m)
        cout << "YES";
    else
        cout << "NO";
}
