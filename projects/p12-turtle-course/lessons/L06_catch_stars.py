"""L6: 综合项目 — 接星星小游戏"""
import turtle
import random

# 分数
score = 0
score_display = turtle.Turtle()
score_display.hideturtle(); score_display.penup()
score_display.goto(0, 260)

def update_score():
    score_display.clear()
    score_display.write(f"⭐ {score}", align="center", font=("Arial", 24, "bold"))

# 玩家
player = turtle.Turtle()
player.shape("turtle"); player.color("green")
player.penup(); player.speed(0)
player.goto(0, -220)

# 星星
star = turtle.Turtle()
star.shape("circle"); star.color("gold")
star.penup(); star.speed(0)
star.shapesize(1.5)

def spawn_star():
    star.goto(random.randint(-280, 280), 280)
    star.color(random.choice(["gold", "yellow", "orange", "white"]))

def move_left():  player.setx(player.xcor() - 30)
def move_right(): player.setx(player.xcor() + 30)

# 游戏循环
def game_loop():
    global score
    star.sety(star.ycor() - 8)  # 星星下落

    # 碰撞检测: 玩家和星星距离 < 30 像素 → 接到
    if player.distance(star) < 30:
        score += 1
        update_score()
        spawn_star()

    # 星星出底 → 重新生成
    if star.ycor() < -300:
        spawn_star()

    screen.ontimer(game_loop, 30)  # 每 30ms 执行一次

screen = turtle.Screen()
screen.title("接星星 ⭐  方向键移动")
screen.bgcolor("#0f172a")
screen.onkey(move_left, "Left")
screen.onkey(move_right, "Right")
screen.listen()

update_score()
spawn_star()
game_loop()
turtle.done()
