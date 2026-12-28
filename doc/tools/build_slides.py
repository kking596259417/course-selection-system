#!/usr/bin/env python3
"""生成《选课系统》展示幻灯片（python-pptx）。"""

from pathlib import Path

from PIL import Image
from pptx import Presentation
from pptx.dml.color import RGBColor
from pptx.enum.shapes import MSO_CONNECTOR, MSO_SHAPE
from pptx.enum.text import MSO_ANCHOR, PP_ALIGN
from pptx.oxml.ns import qn
from pptx.util import Inches, Pt
from lxml import etree


ROOT = Path(__file__).resolve().parents[2]
IMAGES = ROOT / "doc" / "images"
OUTPUT = ROOT / "doc" / "展示幻灯片.pptx"

FONT = "Microsoft YaHei"
CODE_FONT = "Consolas"

NAVY = RGBColor(0x0F, 0x25, 0x40)
NAVY2 = RGBColor(0x18, 0x3A, 0x5E)
BLUE = RGBColor(0x1F, 0x6F, 0xEB)
TEAL = RGBColor(0x0E, 0x9F, 0x8A)
GREEN = RGBColor(0x2F, 0x9D, 0x5B)
ORANGE = RGBColor(0xE0, 0x7A, 0x2E)
PURPLE = RGBColor(0x7B, 0x4D, 0xC4)
RED = RGBColor(0xC0, 0x39, 0x2B)
LIGHT = RGBColor(0xF3, 0xF6, 0xFA)
LIGHT2 = RGBColor(0xE8, 0xEF, 0xF8)
GRAY = RGBColor(0x5B, 0x6B, 0x7C)
DARK = RGBColor(0x1F, 0x2A, 0x37)
WHITE = RGBColor(0xFF, 0xFF, 0xFF)
MUTED = RGBColor(0xB9, 0xC6, 0xD8)
PALE_BLUE = RGBColor(0xDB, 0xE8, 0xFB)
PALE_GREEN = RGBColor(0xDD, 0xF2, 0xE7)
PALE_ORANGE = RGBColor(0xFD, 0xEB, 0xD9)
PALE_PURPLE = RGBColor(0xEB, 0xE3, 0xFA)

SLIDE_W = 13.333
SLIDE_H = 7.5


def set_run_font(run, size=16, bold=False, color=DARK, font=FONT, italic=False):
    run.font.size = Pt(size)
    run.font.bold = bold
    run.font.italic = italic
    run.font.name = font
    run.font.color.rgb = color
    rpr = run._r.get_or_add_rPr()
    ea = rpr.find(qn("a:ea"))
    if ea is None:
        ea = etree.SubElement(rpr, qn("a:ea"))
    ea.set("typeface", font)
    cs = rpr.find(qn("a:cs"))
    if cs is None:
        cs = etree.SubElement(rpr, qn("a:cs"))
    cs.set("typeface", font)


def add_text(
    slide,
    left,
    top,
    width,
    height,
    text,
    size=16,
    bold=False,
    color=DARK,
    align=PP_ALIGN.LEFT,
    anchor=MSO_ANCHOR.TOP,
    font=FONT,
    line_spacing=1.1,
    italic=False,
):
    box = slide.shapes.add_textbox(
        Inches(left), Inches(top), Inches(width), Inches(height)
    )
    frame = box.text_frame
    frame.word_wrap = True
    frame.margin_left = 0
    frame.margin_right = 0
    frame.margin_top = 0
    frame.margin_bottom = 0
    frame.vertical_anchor = anchor
    paragraph = frame.paragraphs[0]
    paragraph.alignment = align
    paragraph.line_spacing = line_spacing
    run = paragraph.add_run()
    run.text = text
    set_run_font(run, size, bold, color, font, italic)
    return box


def add_lines(
    slide,
    left,
    top,
    width,
    height,
    lines,
    size=16,
    color=DARK,
    spacing=6,
    bullet_color=BLUE,
    bullet=True,
    line_spacing=1.15,
):
    box = slide.shapes.add_textbox(
        Inches(left), Inches(top), Inches(width), Inches(height)
    )
    frame = box.text_frame
    frame.word_wrap = True
    frame.margin_left = 0
    frame.margin_right = 0
    frame.margin_top = 0
    frame.margin_bottom = 0
    for index, item in enumerate(lines):
        if isinstance(item, tuple):
            text, level = item
        else:
            text, level = item, 0
        paragraph = frame.paragraphs[0] if index == 0 else frame.add_paragraph()
        paragraph.space_after = Pt(spacing)
        paragraph.line_spacing = line_spacing
        if level > 0:
            paragraph.level = level
        if bullet:
            prefix = "• " if level == 0 else "– "
            prefix_run = paragraph.add_run()
            prefix_run.text = prefix
            set_run_font(prefix_run, size, True, bullet_color if level == 0 else GRAY)
        text_run = paragraph.add_run()
        text_run.text = text
        set_run_font(text_run, size - (1 if level > 0 else 0), False, color)
    return box


def add_rect(slide, left, top, width, height, fill, line=None, radius=None, shape=MSO_SHAPE.RECTANGLE):
    item = slide.shapes.add_shape(
        shape, Inches(left), Inches(top), Inches(width), Inches(height)
    )
    item.fill.solid()
    item.fill.fore_color.rgb = fill
    if line is None:
        item.line.fill.background()
    else:
        item.line.color.rgb = line
        item.line.width = Pt(1)
    if radius is not None and shape == MSO_SHAPE.ROUNDED_RECTANGLE:
        item.adjustments[0] = radius
    item.shadow.inherit = False
    return item


def add_card(
    slide,
    left,
    top,
    width,
    height,
    title,
    lines,
    accent,
    fill=LIGHT,
    title_size=17,
    body_size=12,
    title_color=DARK,
    body_color=GRAY,
):
    add_rect(slide, left, top, width, height, fill, shape=MSO_SHAPE.ROUNDED_RECTANGLE, radius=0.08)
    add_rect(slide, left, top, width, 0.07, accent)
    add_text(slide, left + 0.2, top + 0.22, width - 0.4, 0.4, title, title_size, True, title_color)
    if lines:
        add_lines(
            slide,
            left + 0.2,
            top + 0.72,
            width - 0.4,
            height - 0.85,
            lines,
            body_size,
            body_color,
            spacing=5,
            bullet_color=accent,
            line_spacing=1.1,
        )


def add_header(slide, title, page):
    slide.background.fill.solid()
    slide.background.fill.fore_color.rgb = WHITE
    add_text(slide, 0.7, 0.35, 11.7, 0.7, title, 27, True, NAVY)
    add_rect(slide, 0.7, 1.14, 1.35, 0.06, BLUE)
    add_text(slide, 0.7, 7.08, 7.0, 0.28, "软件工程综合实训 1 · 选课系统 v1.0.0", 9, False, GRAY)
    add_text(slide, 11.9, 7.08, 0.7, 0.28, f"{page:02d}", 9, False, GRAY, PP_ALIGN.RIGHT)


def add_picture_fit(slide, path, left, top, width, height):
    with Image.open(path) as image:
        image_ratio = image.width / image.height
    box_ratio = width / height
    if image_ratio > box_ratio:
        final_width = width
        final_height = width / image_ratio
    else:
        final_height = height
        final_width = height * image_ratio
    final_left = left + (width - final_width) / 2
    final_top = top + (height - final_height) / 2
    return slide.shapes.add_picture(
        str(path),
        Inches(final_left),
        Inches(final_top),
        width=Inches(final_width),
        height=Inches(final_height),
    )


def add_connector(slide, x1, y1, x2, y2, color=GRAY, width=1.5, dashed=False, arrow=True):
    connector = slide.shapes.add_connector(
        MSO_CONNECTOR.STRAIGHT, Inches(x1), Inches(y1), Inches(x2), Inches(y2)
    )
    connector.line.color.rgb = color
    connector.line.width = Pt(width)
    if dashed:
        connector.line.dash_style = 2  # MSO_LINE_DASH_STYLE.DASH
    if arrow:
        connector.line._get_or_add_ln().append(
            etree.SubElement(connector.line._get_or_add_ln(), qn("a:tailEnd"), type="triangle")
        )
    return connector


def add_number_circle(slide, left, top, diameter, text, fill, text_color=WHITE, size=16):
    circle = add_rect(slide, left, top, diameter, diameter, fill, shape=MSO_SHAPE.OVAL)
    frame = circle.text_frame
    frame.margin_left = 0
    frame.margin_right = 0
    frame.margin_top = 0
    frame.margin_bottom = 0
    frame.vertical_anchor = MSO_ANCHOR.MIDDLE
    paragraph = frame.paragraphs[0]
    paragraph.alignment = PP_ALIGN.CENTER
    run = paragraph.add_run()
    run.text = text
    set_run_font(run, size, True, text_color)
    return circle


def style_table_cell(cell, text, size=11, bold=False, color=DARK, fill=None, align=PP_ALIGN.LEFT):
    cell.text = ""
    cell.margin_left = Inches(0.08)
    cell.margin_right = Inches(0.06)
    cell.margin_top = Inches(0.04)
    cell.margin_bottom = Inches(0.03)
    cell.vertical_anchor = MSO_ANCHOR.MIDDLE
    if fill is not None:
        cell.fill.solid()
        cell.fill.fore_color.rgb = fill
    paragraph = cell.text_frame.paragraphs[0]
    paragraph.alignment = align
    run = paragraph.add_run()
    run.text = text
    set_run_font(run, size, bold, color)


def make_presentation():
    prs = Presentation()
    prs.slide_width = Inches(SLIDE_W)
    prs.slide_height = Inches(SLIDE_H)
    blank = prs.slide_layouts[6]

    # ---------- 1. 封面 ----------
    slide = prs.slides.add_slide(blank)
    slide.background.fill.solid()
    slide.background.fill.fore_color.rgb = NAVY
    # 装饰层叠色块
    add_rect(slide, 7.85, 0.0, 5.6, 7.5, NAVY2)
    add_rect(slide, 10.6, -1.2, 4.2, 4.2, RGBColor(0x20, 0x4C, 0x78), shape=MSO_SHAPE.OVAL)
    add_rect(slide, 11.4, 4.3, 2.7, 2.7, RGBColor(0x17, 0x35, 0x57), shape=MSO_SHAPE.OVAL)
    add_rect(slide, 0.7, 1.45, 0.09, 4.4, TEAL)
    add_text(slide, 1.1, 1.35, 7.0, 0.45, "软件工程综合实训 1 · 课程作品", 15, True, MUTED)
    add_text(slide, 1.05, 2.05, 7.2, 1.25, "选课系统", 58, True, WHITE)
    add_text(
        slide,
        1.1,
        3.35,
        7.1,
        0.8,
        "基于四层架构与代管者模式的 C++ 选课系统",
        22,
        False,
        RGBColor(0xDC, 0xE7, 0xF5),
    )
    add_text(
        slide,
        1.1,
        4.25,
        7.2,
        0.45,
        "C++17   ·   PostgreSQL   ·   终端交互   ·   UML 类建模",
        14,
        False,
        RGBColor(0x8E, 0xD5, 0xC9),
    )
    add_text(slide, 1.1, 5.65, 6.8, 0.45, "小组成员：张明 · 李华 · 王芳", 15, False, WHITE)
    add_text(
        slide,
        1.1,
        6.12,
        7.0,
        0.4,
        "2026—2027 学年第 1 学期   |   最终版本 v1.0.0",
        12,
        False,
        MUTED,
    )
    # 右侧四层色条
    layers = [
        ("表现层", "终端菜单 / 交互", RED),
        ("应用逻辑层", "用例编排 / 规则校验", BLUE),
        ("领域层", "实体 / 值对象 / 状态", GREEN),
        ("数据管理层", "代管者 + PostgreSQL", PURPLE),
    ]
    for index, (name, desc, color) in enumerate(layers):
        top = 1.55 + index * 1.18
        add_rect(slide, 8.45, top, 3.85, 0.88, RGBColor(0x24, 0x4A, 0x70), shape=MSO_SHAPE.ROUNDED_RECTANGLE, radius=0.12)
        add_rect(slide, 8.45, top, 0.12, 0.88, color)
        add_text(slide, 8.75, top + 0.1, 3.4, 0.32, name, 16, True, WHITE)
        add_text(slide, 8.75, top + 0.45, 3.4, 0.28, desc, 10, False, MUTED)

    # ---------- 2. 项目概览 ----------
    slide = prs.slides.add_slide(blank)
    add_header(slide, "项目概览：面向三类角色的教学业务闭环", 2)
    roles = [
        ("学", "学生", ["查询教学任务与容量", "选课 / 退课 / 查看成绩", "自动拦截重复与时间冲突"], BLUE, PALE_BLUE),
        ("师", "教师", ["查看本人教学任务与名单", "录入 / 修改成绩", "为本人安排教学任务"], TEAL, PALE_GREEN),
        ("秘", "教学秘书", ["维护课程 / 教师 / 学生", "查看全部教学任务", "安排教学任务与教室"], PURPLE, PALE_PURPLE),
    ]
    for index, (mark, name, items, color, pale) in enumerate(roles):
        left = 0.7 + index * 4.12
        add_rect(slide, left, 1.55, 3.78, 3.15, LIGHT, shape=MSO_SHAPE.ROUNDED_RECTANGLE, radius=0.07)
        add_rect(slide, left, 1.55, 3.78, 0.08, color)
        add_rect(slide, left + 0.28, 1.9, 0.62, 0.62, color, shape=MSO_SHAPE.OVAL)
        add_text(slide, left + 0.28, 2.03, 0.62, 0.35, mark, 20, True, WHITE, PP_ALIGN.CENTER)
        add_text(slide, left + 1.05, 1.92, 2.5, 0.5, name, 21, True, DARK)
        add_lines(slide, left + 0.35, 2.85, 3.1, 1.6, items, 13, GRAY, spacing=7, bullet_color=color)
    add_rect(slide, 0.7, 5.12, 11.95, 1.05, NAVY, shape=MSO_SHAPE.ROUNDED_RECTANGLE, radius=0.08)
    add_text(
        slide,
        1.0,
        5.32,
        11.35,
        0.62,
        "目标：用面向对象方法实现选课系统；业务规则由领域对象承载，数据持久化由代管者隔离。",
        16,
        True,
        WHITE,
    )
    metrics = [
        ("3", "类角色"),
        ("4", "层架构"),
        ("6", "张数据表"),
        ("8", "组单元测试"),
    ]
    for index, (value, label) in enumerate(metrics):
        left = 0.7 + index * 3.02
        add_text(slide, left, 6.42, 0.7, 0.45, value, 25, True, BLUE)
        add_text(slide, left + 0.62, 6.5, 1.9, 0.35, label, 12, False, GRAY)

    # ---------- 3. 功能与业务流程 ----------
    slide = prs.slides.add_slide(blank)
    add_header(slide, "功能与业务流程：排课 → 修课 → 评课", 3)
    steps = [
        ("1", "排课", "教学秘书 / 教师", "确定课程、教师、学期、容量、时间、教室", TEAL, PALE_GREEN),
        ("2", "修课", "学生", "查询任务、选课、退课、查看成绩", BLUE, PALE_BLUE),
        ("3", "评课", "教师", "查看名单、录入 / 修改 0—100 分成绩", ORANGE, PALE_ORANGE),
    ]
    for index, (number, name, actor, desc, color, pale) in enumerate(steps):
        left = 0.7 + index * 4.12
        add_rect(slide, left, 1.55, 3.55, 2.05, pale, shape=MSO_SHAPE.ROUNDED_RECTANGLE, radius=0.08)
        add_number_circle(slide, left + 0.25, 1.78, 0.52, number, color)
        add_text(slide, left + 0.92, 1.75, 2.4, 0.45, name, 23, True, DARK)
        add_text(slide, left + 0.92, 2.2, 2.4, 0.3, actor, 11, True, color)
        add_text(slide, left + 0.28, 2.72, 3.0, 0.65, desc, 12, False, GRAY)
        if index < 2:
            add_text(slide, left + 3.58, 2.2, 0.45, 0.45, "→", 24, True, GRAY, PP_ALIGN.CENTER)
    add_card(
        slide,
        0.7,
        3.95,
        5.8,
        2.8,
        "基础功能",
        [
            "学生：查看教学任务、选课、退课、查看成绩",
            "教师：查看教学任务、查看选课名单、评课",
            "教学秘书：课程 / 教师 / 学生维护与排课",
            "公共：登录校验、角色权限、PostgreSQL 持久化",
        ],
        BLUE,
        title_size=18,
        body_size=13,
    )
    add_card(
        slide,
        6.85,
        3.95,
        5.8,
        2.8,
        "扩展功能与规则",
        [
            "容量校验与退课释放名额",
            "同一学期时间冲突检测（学生 / 教师 / 教室）",
            "重复选课校验、成绩范围与状态迁移",
            "终端离线模式、一键演示、系统应用菜单启动",
        ],
        ORANGE,
        title_size=18,
        body_size=13,
    )

    # ---------- 4. 四层架构 ----------
    slide = prs.slides.add_slide(blank)
    add_header(slide, "四层架构：依赖自上而下，业务规则下沉领域层", 4)
    architecture = IMAGES / "uml_layered_architecture.png"
    add_picture_fit(slide, architecture, 0.55, 1.4, 7.55, 5.35)
    layer_rows = [
        ("表现层", "ConsoleUI 终端菜单、输入输出", RED),
        ("应用逻辑层", "CourseSelectionController 用例编排", BLUE),
        ("领域层", "Person 体系、Course、Schedule、TeachingTask、Enrollment", GREEN),
        ("数据管理层", "ICustodian 接口 + PostgreSQL / 内存实现", PURPLE),
    ]
    for index, (name, desc, color) in enumerate(layer_rows):
        top = 1.45 + index * 1.08
        add_rect(slide, 8.35, top, 4.35, 0.88, LIGHT, shape=MSO_SHAPE.ROUNDED_RECTANGLE, radius=0.1)
        add_rect(slide, 8.35, top, 0.1, 0.88, color)
        add_text(slide, 8.62, top + 0.1, 3.9, 0.3, name, 14, True, DARK)
        add_text(slide, 8.62, top + 0.44, 3.9, 0.38, desc, 10, False, GRAY)
    add_text(
        slide,
        8.35,
        5.95,
        4.35,
        0.9,
        "依赖方向：表现层 → 应用逻辑层 → 领域层 / 数据接口；领域层不依赖数据库、终端或框架。",
        11,
        False,
        GRAY,
        font=FONT,
        line_spacing=1.25,
    )

    # ---------- 5. UML 类模型 ----------
    slide = prs.slides.add_slide(blank)
    add_header(slide, "UML 类模型：领域对象与业务行为一致", 5)
    add_picture_fit(slide, IMAGES / "uml_class_model.png", 0.55, 1.35, 4.75, 5.55)
    model_points = [
        "Person 抽象基类：Student / Teacher / Secretary 继承并多态实现 roleName()。",
        "TeachingTask 组合 Schedule：时间冲突规则集中在 Schedule::overlaps，学生 / 教师 / 教室三处复用。",
        "Enrollment 是带状态和成绩的关联实体：SELECTED → DROPPED / GRADED，GRADED 可修改成绩。",
        "关联使用标识（courseCode / teacherId / taskId），与数据库外键列一致，避免领域层持有数据对象。",
        "领域行为：hasSeat()、conflictsWith()、drop()、assignGrade() 都有中文注释与单元测试。",
    ]
    add_lines(
        slide,
        5.55,
        1.55,
        7.15,
        4.4,
        model_points,
        14,
        DARK,
        spacing=12,
        bullet_color=GREEN,
        line_spacing=1.2,
    )
    add_rect(slide, 5.55, 6.1, 7.15, 0.52, LIGHT2, shape=MSO_SHAPE.ROUNDED_RECTANGLE, radius=0.1)
    add_text(
        slide,
        5.75,
        6.22,
        6.8,
        0.3,
        "图：doc/images/uml_class_model.png（Graphviz 渲染，字段 / 方法与 src/domain 一致）",
        10,
        False,
        GRAY,
    )

    # ---------- 6. 代管者模式 ----------
    slide = prs.slides.add_slide(blank)
    add_header(slide, "数据管理层：代管者模式隔离 SQL 与持久化实现", 6)
    # 左侧自绘结构图
    add_rect(slide, 0.75, 1.55, 4.4, 0.75, PALE_BLUE, shape=MSO_SHAPE.ROUNDED_RECTANGLE, radius=0.12)
    add_text(slide, 0.95, 1.72, 4.0, 0.35, "CourseSelectionController", 15, True, BLUE, PP_ALIGN.CENTER)
    add_rect(slide, 1.25, 2.75, 3.4, 0.78, PALE_PURPLE, shape=MSO_SHAPE.ROUNDED_RECTANGLE, radius=0.12)
    add_text(slide, 1.4, 2.86, 3.1, 0.25, "«interface»", 10, True, PURPLE, PP_ALIGN.CENTER)
    add_text(slide, 1.4, 3.08, 3.1, 0.32, "ICustodian", 17, True, PURPLE, PP_ALIGN.CENTER)
    add_connector(slide, 2.95, 2.3, 2.95, 2.75, color=BLUE)
    add_text(slide, 3.05, 2.34, 1.2, 0.28, "依赖", 9, False, GRAY)
    add_rect(slide, 0.75, 4.1, 2.05, 0.72, PALE_GREEN, shape=MSO_SHAPE.ROUNDED_RECTANGLE, radius=0.12)
    add_text(slide, 0.88, 4.25, 1.8, 0.4, "PostgresCustodian", 12, True, GREEN, PP_ALIGN.CENTER)
    add_rect(slide, 3.15, 4.1, 2.0, 0.72, PALE_ORANGE, shape=MSO_SHAPE.ROUNDED_RECTANGLE, radius=0.12)
    add_text(slide, 3.25, 4.25, 1.8, 0.4, "InMemoryCustodian", 12, True, ORANGE, PP_ALIGN.CENTER)
    add_connector(slide, 1.78, 4.1, 2.35, 3.53, color=GREEN, dashed=True)
    add_connector(slide, 4.15, 4.1, 3.55, 3.53, color=ORANGE, dashed=True)
    add_text(slide, 3.55, 3.55, 0.8, 0.25, "实现", 9, False, GRAY)
    add_rect(slide, 0.75, 5.25, 2.05, 0.7, LIGHT, shape=MSO_SHAPE.ROUNDED_RECTANGLE, radius=0.12)
    add_text(slide, 0.88, 5.38, 1.8, 0.35, "Database (libpq)", 12, True, DARK, PP_ALIGN.CENTER)
    add_connector(slide, 1.78, 5.25, 1.78, 4.82, color=GRAY)
    add_rect(slide, 3.15, 5.25, 2.0, 0.7, RGBColor(0xF7, 0xF1, 0xFD), shape=MSO_SHAPE.ROUNDED_RECTANGLE, radius=0.12)
    add_text(slide, 3.25, 5.38, 1.8, 0.35, "PostgreSQL 18", 12, True, PURPLE, PP_ALIGN.CENTER)
    add_connector(slide, 2.8, 5.6, 3.15, 5.6, color=GRAY)
    add_text(slide, 0.82, 6.28, 4.35, 0.3, "内存容器（单元测试 / 离线演示）", 10, False, GRAY)
    add_card(
        slide,
        5.55,
        1.5,
        7.1,
        2.35,
        "统一入口，隔离数据库细节",
        [
            "应用层只持有 ICustodian&，SQL、列名、序列、空值处理封装在代管者中",
            "PostgreSQL 与内存两种实现可替换；测试无需启动数据库",
            "PQexecParams 参数化查询，INSERT 后回填 task_id / enrollment_id / selected_at",
        ],
        PURPLE,
        title_size=16,
        body_size=12,
    )
    add_card(
        slide,
        5.55,
        4.05,
        7.1,
        2.35,
        "数据库保障与自动建表",
        [
            "6 张表：students / teachers / secretaries / courses / teaching_tasks / enrollments",
            "部分唯一索引保证同一学生同一任务最多一条活跃记录",
            "PostgresCustodian 构造时执行 CREATE TABLE IF NOT EXISTS，兼容手工初始化",
        ],
        GREEN,
        title_size=16,
        body_size=12,
    )

    # ---------- 7. 关键业务规则 ----------
    slide = prs.slides.add_slide(blank)
    add_header(slide, "关键业务规则：领域层、应用层与数据库三重保障", 7)
    rule_cards = [
        ("重复选课", ["活跃记录（SELECTED / GRADED）唯一", "应用层先查；数据库部分唯一索引兜底"], BLUE, PALE_BLUE),
        ("容量限制", ["TeachingTask::hasSeat 判断", "已选人数 = SELECTED + GRADED", "退课后释放名额"], TEAL, PALE_GREEN),
        ("时间冲突", ["Schedule::overlaps", "同星期 + 周次重叠 + 节次重叠", "学生选课、教师排课、教室排课复用"], ORANGE, PALE_ORANGE),
        ("评分权限", ["仅本人教学任务的活跃记录", "0—100 分，可修改", "已退课记录不能评分"], PURPLE, PALE_PURPLE),
    ]
    for index, (name, items, color, pale) in enumerate(rule_cards):
        left = 0.7 + index * 3.02
        add_card(
            slide,
            left,
            1.55,
            2.78,
            2.75,
            name,
            items,
            color,
            fill=pale,
            title_size=16,
            body_size=11,
        )
    # 状态流
    add_text(slide, 0.7, 4.48, 3.0, 0.35, "Enrollment 状态机", 15, True, NAVY)
    state_y = 4.98
    add_rect(slide, 0.75, state_y, 1.8, 0.62, LIGHT2, shape=MSO_SHAPE.ROUNDED_RECTANGLE, radius=0.15)
    add_text(slide, 0.75, state_y + 0.15, 1.8, 0.32, "未选课", 12, True, GRAY, PP_ALIGN.CENTER)
    add_rect(slide, 3.15, state_y, 1.8, 0.62, PALE_BLUE, shape=MSO_SHAPE.ROUNDED_RECTANGLE, radius=0.15)
    add_text(slide, 3.15, state_y + 0.15, 1.8, 0.32, "SELECTED", 12, True, BLUE, PP_ALIGN.CENTER)
    add_rect(slide, 8.75, state_y, 1.8, 0.62, PALE_GREEN, shape=MSO_SHAPE.ROUNDED_RECTANGLE, radius=0.15)
    add_text(slide, 8.75, state_y + 0.15, 1.8, 0.32, "GRADED", 12, True, GREEN, PP_ALIGN.CENTER)
    add_rect(slide, 3.15, state_y + 1.05, 1.8, 0.62, PALE_ORANGE, shape=MSO_SHAPE.ROUNDED_RECTANGLE, radius=0.15)
    add_text(slide, 3.15, state_y + 1.2, 1.8, 0.32, "DROPPED", 12, True, ORANGE, PP_ALIGN.CENTER)
    add_connector(slide, 2.55, state_y + 0.31, 3.15, state_y + 0.31, color=BLUE)
    add_connector(slide, 4.95, state_y + 0.31, 8.75, state_y + 0.31, color=GREEN)
    add_connector(slide, 4.05, state_y + 0.62, 4.05, state_y + 1.05, color=ORANGE)
    add_text(slide, 2.55, state_y + 0.02, 0.75, 0.25, "选课", 9, True, GRAY)
    add_text(slide, 5.85, state_y + 0.02, 1.3, 0.25, "教师评分", 9, True, GRAY)
    add_text(slide, 4.2, state_y + 0.66, 0.8, 0.25, "退课", 9, True, GRAY)
    add_text(
        slide,
        5.2,
        state_y + 1.18,
        3.2,
        0.3,
        "退课释放名额，不再参与容量与冲突判断",
        9,
        False,
        GRAY,
    )
    add_text(
        slide,
        8.75,
        state_y + 0.7,
        3.3,
        0.3,
        "GRADED → GRADED：修改成绩",
        9,
        False,
        GRAY,
    )
    add_text(
        slide,
        0.7,
        6.72,
        11.95,
        0.28,
        "数据库约束：课程代码、教师编号、学生编号、成绩、容量、节次、周次均有 CHECK / 外键 / 唯一索引。",
        10,
        False,
        GRAY,
    )

    # ---------- 8. 关键技术难点 ----------
    slide = prs.slides.add_slide(blank)
    add_header(slide, "关键技术难点与解决思路", 8)
    difficulties = [
        (
            "对象—关系映射",
            "Schedule 是值对象，数据库按五列存储",
            "显式映射 weekday / startPeriod / endPeriod / startWeek / endWeek；插入后回填主键与选课时间。",
            BLUE,
            PALE_BLUE,
        ),
        (
            "冲突算法复用",
            "学生选课、教师排课、教室排课都要判断时间冲突",
            "统一为 Schedule::overlaps；条件为同星期、周次区间重叠、节次区间重叠。",
            ORANGE,
            PALE_ORANGE,
        ),
        (
            "分层解耦与测试",
            "单元测试不想依赖 PostgreSQL",
            "控制器依赖 ICustodian；InMemoryCustodian 与 PostgresCustodian 实现同一接口。",
            TEAL,
            PALE_GREEN,
        ),
        (
            "状态一致性",
            "选课、退课、评分涉及多处状态变化",
            "领域方法管状态，控制器校验权限与归属，数据库用 CHECK / 部分唯一索引兜底。",
            PURPLE,
            PALE_PURPLE,
        ),
    ]
    for index, (title, problem, solution, color, pale) in enumerate(difficulties):
        col = index % 2
        row = index // 2
        left = 0.7 + col * 6.08
        top = 1.52 + row * 2.62
        add_rect(slide, left, top, 5.75, 2.35, pale, shape=MSO_SHAPE.ROUNDED_RECTANGLE, radius=0.07)
        add_number_circle(slide, left + 0.22, top + 0.22, 0.48, str(index + 1), color, size=14)
        add_text(slide, left + 0.86, top + 0.2, 4.6, 0.35, title, 17, True, DARK)
        add_text(slide, left + 0.86, top + 0.62, 4.65, 0.35, problem, 10, True, color)
        add_text(slide, left + 0.25, top + 1.12, 5.2, 1.0, solution, 12, False, GRAY, line_spacing=1.2)

    # ---------- 9. 部署与运行结果 ----------
    slide = prs.slides.add_slide(blank)
    add_header(slide, "部署与运行结果：从应用菜单启动，真实数据库落库", 9)
    add_picture_fit(slide, IMAGES / "console_demo_slide.png", 0.55, 1.5, 5.35, 2.75)
    add_text(slide, 0.75, 1.18, 5.0, 0.25, "终端运行节选（真实输出摘要）", 9, False, GRAY)
    add_rect(slide, 0.55, 4.55, 5.35, 2.0, RGBColor(0x0B, 0x0E, 0x14), shape=MSO_SHAPE.ROUNDED_RECTANGLE, radius=0.04)
    db_lines = [
        "psql> SELECT student_id, task_id, status, score",
        "      FROM enrollments ORDER BY enrollment_id;",
        "S2025002 |   1 | GRADED   | 91.50",
        "S2025003 |   3 | SELECTED |",
        "S2025001 |   1 | GRADED   | 95.00",
        "S2025001 |   4 | DROPPED  |",
    ]
    for index, line in enumerate(db_lines):
        color = RGBColor(0x7E, 0xE7, 0x87) if index >= 2 else RGBColor(0x79, 0xC0, 0xFF)
        add_text(
            slide,
            0.75,
            4.68 + index * 0.27,
            5.0,
            0.25,
            line,
            9,
            False,
            color,
            font=CODE_FONT,
        )
    deploy_steps = [
        ("初始化数据库", "./scripts/setup_db.sh --reset"),
        ("构建项目", "./scripts/build.sh"),
        ("安装到应用菜单", "sudo ./scripts/install.sh"),
        ("从系统菜单启动", "搜索“选课系统” → Terminal=true"),
    ]
    for index, (title, command) in enumerate(deploy_steps):
        top = 1.55 + index * 1.02
        add_number_circle(slide, 6.2, top + 0.08, 0.38, str(index + 1), BLUE, size=11)
        add_text(slide, 6.75, top, 6.0, 0.3, title, 14, True, DARK)
        add_rect(slide, 6.75, top + 0.34, 6.05, 0.42, RGBColor(0xF1, 0xF4, 0xF8), shape=MSO_SHAPE.ROUNDED_RECTANGLE, radius=0.1)
        add_text(slide, 6.92, top + 0.41, 5.75, 0.28, command, 11, False, NAVY, font=CODE_FONT)
    add_rect(slide, 6.2, 5.82, 6.6, 0.92, LIGHT2, shape=MSO_SHAPE.ROUNDED_RECTANGLE, radius=0.1)
    add_text(
        slide,
        6.42,
        5.93,
        6.2,
        0.68,
        "运行结果：选课号 3 创建成功；冲突任务被拦截；教师评分 95.0；退课状态 DROPPED；新教学任务 7 写入数据库。",
        12,
        True,
        NAVY,
        line_spacing=1.2,
    )

    # ---------- 10. 测试与质量 ----------
    slide = prs.slides.add_slide(blank)
    add_header(slide, "测试与质量：规则可验证，版本可构建", 10)
    metrics = [
        ("8", "组单元测试", "领域 + 控制器", BLUE),
        ("100%", "单元测试通过", "无数据库依赖", TEAL),
        ("全部提交", "逐提交构建", "dev 分支每个提交", GREEN),
        ("真库验证", "PostgreSQL 集成", "INSERT / UPDATE 落库", PURPLE),
    ]
    for index, (value, label, detail, color) in enumerate(metrics):
        left = 0.7 + index * 3.02
        add_rect(slide, left, 1.55, 2.78, 1.55, LIGHT, shape=MSO_SHAPE.ROUNDED_RECTANGLE, radius=0.08)
        add_text(slide, left + 0.22, 1.7, 2.4, 0.6, value, 27, True, color)
        add_text(slide, left + 0.22, 2.32, 2.4, 0.3, label, 13, True, DARK)
        add_text(slide, left + 0.22, 2.65, 2.4, 0.28, detail, 10, False, GRAY)
    add_card(
        slide,
        0.7,
        3.42,
        5.8,
        2.35,
        "覆盖场景",
        [
            "领域：Schedule 重叠、Enrollment 状态与成绩、TeachingTask 容量与冲突",
            "控制器：登录与权限、选课 / 重复 / 容量 / 时间冲突、教师评分隔离、排课冲突",
            "集成：学生选课 → 教师评分 → 学生查成绩 → 退课 → 秘书排课",
        ],
        BLUE,
        title_size=16,
        body_size=12,
    )
    add_card(
        slide,
        6.85,
        3.42,
        5.8,
        2.35,
        "验证命令",
        [
            "cmake -S . -B build && cmake --build build -j",
            "ctest --test-dir build --output-on-failure",
            "./scripts/setup_db.sh --reset && ./build/course-selection < scripts/demo_input.txt",
        ],
        GREEN,
        title_size=16,
        body_size=12,
    )
    add_text(
        slide,
        0.7,
        6.05,
        11.95,
        0.4,
        "边界测试：重复选课、容量已满、非法成绩、越权操作、已退课评分、已评成绩退课、重复课程 / 人员。",
        11,
        False,
        GRAY,
    )

    # ---------- 11. 模型—实现一致性 ----------
    slide = prs.slides.add_slide(blank)
    add_header(slide, "从模型到代码：UML 类、C++ 类与数据库表一一对应", 11)
    rows = [
        ("Person 体系", "Person / Student / Teacher / Secretary", "students / teachers / secretaries", "roleName() 多态；学生 / 教师 / 秘书表"),
        ("Course", "Course", "courses", "课程代码主键；学分、学时 CHECK"),
        ("Schedule", "Schedule（值对象）", "teaching_tasks 的 5 个时间列", "overlaps() / toString()；时间冲突复用"),
        ("TeachingTask", "TeachingTask", "teaching_tasks", "容量 CHECK；hasSeat() / conflictsWith()"),
        ("Enrollment", "Enrollment + EnrollmentStatus", "enrollments", "状态 CHECK；成绩 CHECK；部分唯一索引"),
    ]
    table = slide.shapes.add_table(
        len(rows) + 1, 4, Inches(0.7), Inches(1.55), Inches(11.95), Inches(4.65)
    ).table
    table.columns[0].width = Inches(2.35)
    table.columns[1].width = Inches(3.3)
    table.columns[2].width = Inches(3.1)
    table.columns[3].width = Inches(3.2)
    headers = ["UML 类", "C++ 实现", "PostgreSQL 表", "一致性要点"]
    for col, header in enumerate(headers):
        style_table_cell(table.cell(0, col), header, 12, True, WHITE, NAVY)
    for row_index, row in enumerate(rows, start=1):
        fill = WHITE if row_index % 2 == 1 else LIGHT
        for col, value in enumerate(row):
            style_table_cell(table.cell(row_index, col), value, 11, False, DARK, fill)
    add_rect(slide, 0.7, 6.45, 11.95, 0.5, LIGHT2, shape=MSO_SHAPE.ROUNDED_RECTANGLE, radius=0.1)
    add_text(
        slide,
        0.9,
        6.55,
        11.6,
        0.3,
        "UML 字段、方法名与 src/domain 的 C++ 类一致；doc/03_UML类模型.md 给出逐项对应表，代码中保留中文业务注释。",
        11,
        False,
        GRAY,
    )

    # ---------- 12. 分工与心得 ----------
    slide = prs.slides.add_slide(blank)
    add_header(slide, "团队分工与心得体会", 12)
    members = [
        (
            "张",
            "张明",
            "组长 · 领域层 / 架构",
            ["领域建模与领域层实现", "UML 类图与架构文档", "主程序集成与版本发布"],
            "把规则放进领域对象，模型才真正指导代码。",
            BLUE,
            PALE_BLUE,
        ),
        (
            "李",
            "李华",
            "数据层 / 测试 / 部署",
            ["代管者接口与 PostgreSQL 实现", "单元测试与集成测试", "建库、构建与部署脚本"],
            "接口隔离让数据库可替换，测试也更快。",
            TEAL,
            PALE_GREEN,
        ),
        (
            "王",
            "王芳",
            "应用层 / 表现层 / 展示",
            ["应用逻辑控制器", "终端菜单与交互流程", "需求文档、PPT 与展示脚本"],
            "控制器把用例串起来，分层边界更清晰。",
            PURPLE,
            PALE_PURPLE,
        ),
    ]
    for index, (mark, name, role, tasks, insight, color, pale) in enumerate(members):
        left = 0.7 + index * 4.12
        add_rect(slide, left, 1.5, 3.78, 4.25, pale, shape=MSO_SHAPE.ROUNDED_RECTANGLE, radius=0.07)
        add_rect(slide, left + 0.25, 1.75, 0.75, 0.75, color, shape=MSO_SHAPE.OVAL)
        add_text(slide, left + 0.25, 1.9, 0.75, 0.4, mark, 22, True, WHITE, PP_ALIGN.CENTER)
        add_text(slide, left + 1.15, 1.78, 2.4, 0.4, name, 21, True, DARK)
        add_text(slide, left + 1.15, 2.2, 2.4, 0.3, role, 10, True, color)
        add_lines(slide, left + 0.3, 2.9, 3.2, 1.5, tasks, 12, DARK, spacing=7, bullet_color=color)
        add_rect(slide, left + 0.3, 4.6, 3.2, 0.85, WHITE, shape=MSO_SHAPE.ROUNDED_RECTANGLE, radius=0.1)
        add_text(slide, left + 0.5, 4.72, 2.8, 0.65, "“" + insight + "”", 11, False, GRAY, line_spacing=1.15)
    add_rect(slide, 0.7, 6.0, 11.95, 0.65, NAVY, shape=MSO_SHAPE.ROUNDED_RECTANGLE, radius=0.1)
    add_text(
        slide,
        0.95,
        6.14,
        11.45,
        0.35,
        "Git：dev（日常开发 + doc/）→ release（发布 v1.0.0）；每位成员不少于 5 次有效提交；每个提交均可构建。",
        12,
        True,
        WHITE,
        PP_ALIGN.CENTER,
    )

    # ---------- 13. 结束页 ----------
    slide = prs.slides.add_slide(blank)
    slide.background.fill.solid()
    slide.background.fill.fore_color.rgb = NAVY
    add_rect(slide, -1.0, -1.0, 4.0, 4.0, NAVY2, shape=MSO_SHAPE.OVAL)
    add_rect(slide, 10.9, 4.8, 3.6, 3.6, NAVY2, shape=MSO_SHAPE.OVAL)
    add_rect(slide, 0.9, 2.05, 0.1, 2.6, TEAL)
    add_text(slide, 1.35, 2.0, 9.0, 1.0, "谢谢观看", 54, True, WHITE)
    add_text(
        slide,
        1.38,
        3.15,
        9.2,
        0.55,
        "选课系统 v1.0.0  ·  四层架构 + 代管者模式 + PostgreSQL",
        19,
        False,
        RGBColor(0xDC, 0xE7, 0xF5),
    )
    add_text(
        slide,
        1.38,
        4.15,
        9.2,
        0.4,
        "GitHub 仓库：见提交给课代表的链接",
        13,
        False,
        MUTED,
    )
    add_text(
        slide,
        1.38,
        4.65,
        9.2,
        0.4,
        "演示账号：S2025001 / T001 / SEC001",
        13,
        False,
        MUTED,
    )
    add_text(
        slide,
        1.38,
        6.15,
        9.2,
        0.4,
        "软件工程综合实训 1  |  2026—2027 学年第 1 学期",
        11,
        False,
        MUTED,
    )

    return prs


def main():
    prs = make_presentation()
    OUTPUT.parent.mkdir(parents=True, exist_ok=True)
    prs.save(OUTPUT)
    print(f"已生成 {OUTPUT}（{len(prs.slides)} 页）")


if __name__ == "__main__":
    main()
