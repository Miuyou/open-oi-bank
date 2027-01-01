#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, m, len = 0, align = 1;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        int s, a;
        cin >> s >> a;
        len = max(len, s);
        align = max(align, a);
    }
    int size = (len + align - 1) / align * align;
    cout << size << ' ' << 1LL * size * m;
}
