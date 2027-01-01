"""教学目录的遍历顺序。"""


def study_paths(tree, primary_only=False):
    """按学科的教学次序走到各节点。一个入口在不同学科可以有不同的上级。"""

    def visit(sub, key, trail):
        if primary_only and key in tree["entries"] and tree["entries"][key][0] != sub:
            return
        path = (*trail, key)
        yield sub, path
        if key in tree["groups"]:
            kids = tree["groups"][key]["children"]
        elif key in tree["nodes"]:
            kids = tree["nodes"][key].get("children", [])
        else:
            kids = tree["roots"].get(key, [])
        for child in kids:
            yield from visit(sub, child, path)

    for sub, keys in tree["subjects"].items():
        for code in keys:
            yield from visit(sub, code, ())


def practice_goals(tree):
    """按实际学习入口筛掉阅读章。一个训练目标可能有多个学科入口。"""
    for sub, path in study_paths(tree, primary_only=True):
        node = tree["nodes"].get(path[-1], {})
        if sub != tree["reading"] and "cores" in node:
            yield sub, path, node
