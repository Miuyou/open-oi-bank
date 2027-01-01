#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
bool used[N];
vector<int> a, b;
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        if (used[x] || used[y])
            continue;
        used[x] = used[y] = true;
        a.push_back(i);
        b.push_back(x);
        b.push_back(y);
    }
    cout << a.size();
    for (int x : a)
        printf(" %d", x);
    cout << "\n"
         << b.size();
    for (int x : b)
        printf(" %d", x);
}
