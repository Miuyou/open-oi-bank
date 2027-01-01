#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
set<int> leaf;
int d[N];
int main()
{
    int n;
    string s;
    cin >> n >> s;
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
        d[x]++;
        d[y]++;
    }
    for (int i = 1; i <= n; ++i)
    {
        if (d[i] == 1)
            leaf.insert(i);
    }
    for (char op : s)
    {
        int x = op == 'L' ? *leaf.begin() : *leaf.rbegin();
        leaf.erase(x);
        d[x] = 0;
        for (int y : v[x])
        {
            if (!d[y])
                continue;
            printf("%d ", y);
            if (--d[y] == 1)
                leaf.insert(y);
            break;
        }
    }
    printf("\n%d %d\n", *leaf.begin(), *leaf.rbegin());
}
