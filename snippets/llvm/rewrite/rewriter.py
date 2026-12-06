"""

https://libclang.readthedocs.io/en/latest/
https://ykiko.me/en/articles/669360731/

"""

import clang.cindex as CX

def rewrite(node: CX.Cursor, rewriter: CX.Rewriter):
    global tu

    print(node.kind, "{")
    print("\tDisplay:", node.displayname)
    print("\tSpelling:", node.spelling)
    print("\tExtent:", node.extent)
    print("}")
    print()

    if node.kind in (CX.CursorKind.VAR_DECL, CX.CursorKind.DECL_REF_EXPR):
        if node.spelling in ("a", "d", "e"):
            start = node.location
            end = CX.SourceLocation.from_offset(tu, start.file, start.offset+len(node.spelling))
            extent = CX.SourceRange.from_locations(start, end)
            rewriter.replace_text(extent, "rewrite_%s" % (node.spelling))
        elif node.spelling == "func":
            rewriter.insert_text_before(node.location, "rewrite_")
    elif node.kind == CX.CursorKind.FUNCTION_DECL:
        if node.spelling == "func":
            rewriter.insert_text_before(node.location, "rewrite_")

    for child in node.get_children():
        rewrite(child, rewriter)


index = CX.Index.create()
tu = index.parse('main.cpp', args=['-std=c++20'])
rewriter = CX.Rewriter.create(tu)
rewrite(tu.cursor, rewriter)
print("%")
rewriter.write_main_file_to_stdout()
