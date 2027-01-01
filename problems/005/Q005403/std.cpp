#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin >> n;
    int t = 1;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        if (t == 0)
        {
            puts("NO");
            return 0;
        }
        t += x ? 1 : -1;
    }
    puts(t == 0 ? "YES" : "NO");
}
