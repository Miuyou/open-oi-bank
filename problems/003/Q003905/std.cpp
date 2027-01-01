#include <bits/stdc++.h>
using namespace std;
pair<int, int> dir(int x, int y)
{
    if (x < 0 || (!x && y < 0))
        x = -x, y = -y;
    int g = gcd(x, y);
    return {x / g, y / g};
}
int main()
{
    int n, a, b;
    cin >> n >> a >> b;
    set<pair<int, int>> s;
    while (n--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        if (x != a || y != b)
            s.insert(dir(x - a, y - b));
    }
    cout << max(1, int(s.size()));
}
