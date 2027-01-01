#include <bits/stdc++.h>
using namespace std;
vector<int> a[200010];
int main()
{
    int n, q;
    cin >> n >> q;
    while (q--)
    {
        int x, y;
        cin >> x >> y;
        if (y)
            a[x].push_back(y);
        else if (a[x].empty())
            puts("-1");
        else
        {
            printf("%d\n", a[x].back());
            a[x].pop_back();
        }
    }
}
