#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, b;
    cin >> n >> b;
    int size = 0, cnt = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        size += to_string(x).size() + (i > 1);
        if (size <= b)
            ++cnt;
    }
    cout << cnt << ' ' << min(n, b / 4);
}
