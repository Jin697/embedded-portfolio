"""L4: 函数与万花筒 — 用 def 创造重复图案"""
import turtle
import random

t = turtle.Turtle()
t.speed(0)
turtle.colormode(255)

def random_color():
    """返回一个随机 RGB 颜色"""
    return (random.randint(50, 255),
            random.randint(50, 255),
            random.randint(50, 255))

def draw_petal(size):
    """画一片花瓣: 两个弧线"""
    t.color(random_color())
    t.circle(size, 60)   # 弧线
    t.left(120)
    t.circle(size, 60)   # 弧线
    t.left(120)

# 万花筒: 6 个花瓣转一圈
for _ in range(6):
    draw_petal(100)
    t.right(60)

t.hideturtle()
turtle.done()
