import sys

import pygame
from pygame.locals import *


FPS = 60

pygame.init()
fpsClock=pygame.time.Clock()

SCREEN_WIDTH, SCREEN_HEIGHT = 1024, 600
screen = pygame.display.set_mode((SCREEN_WIDTH, SCREEN_HEIGHT), 0, 32)

clock = pygame.time.Clock()


AMIGA_BORDER_WIDTH = 6
AMIGA_BORDER_HEIGHT = int(AMIGA_BORDER_WIDTH / 2)
AMIGA_HEADER_HEIGHT = AMIGA_BORDER_WIDTH * 5 + AMIGA_BORDER_HEIGHT


def draw_amiga_window(screen, foreground, background, black, x, y, w, h):
    pygame.draw.rect(screen, foreground, (x, y, w, h))
    pygame.draw.rect(screen, background, (x + AMIGA_BORDER_WIDTH, y + AMIGA_HEADER_HEIGHT, w - AMIGA_BORDER_WIDTH * 2, h - AMIGA_HEADER_HEIGHT - AMIGA_BORDER_HEIGHT))

    # resize button
    pygame.draw.rect(screen, foreground, (
        x + w - AMIGA_BORDER_WIDTH * 5 - AMIGA_BORDER_HEIGHT,
        y + h - AMIGA_BORDER_WIDTH * 3 - AMIGA_BORDER_HEIGHT * 4,
        AMIGA_BORDER_WIDTH * 4 + AMIGA_BORDER_HEIGHT,
        AMIGA_BORDER_WIDTH * 3 + AMIGA_BORDER_HEIGHT * 3))
    pygame.draw.rect(screen, black, (
        x + w - AMIGA_BORDER_WIDTH * 4 - AMIGA_BORDER_HEIGHT,
        y + h - AMIGA_BORDER_WIDTH * 3 - AMIGA_BORDER_HEIGHT * 3,
        AMIGA_BORDER_WIDTH + AMIGA_BORDER_HEIGHT,
        AMIGA_BORDER_WIDTH + AMIGA_BORDER_HEIGHT))

    tx = x + w - AMIGA_BORDER_WIDTH * 3
    ty = y + h - AMIGA_BORDER_WIDTH * 2 - AMIGA_BORDER_HEIGHT * 2

    pygame.draw.rect(screen, black, (
        tx,
        ty,
        AMIGA_BORDER_WIDTH * 2,
        AMIGA_BORDER_WIDTH * 2 + AMIGA_BORDER_HEIGHT))

    # close button
    pygame.draw.rect(screen, background, (x + AMIGA_BORDER_WIDTH, y + AMIGA_BORDER_HEIGHT, AMIGA_BORDER_WIDTH * 5, AMIGA_HEADER_HEIGHT - AMIGA_BORDER_WIDTH - AMIGA_BORDER_HEIGHT))
    pygame.draw.rect(screen, foreground, (x + AMIGA_BORDER_WIDTH * 2, y + AMIGA_BORDER_HEIGHT * 2, AMIGA_BORDER_WIDTH * 3, AMIGA_BORDER_WIDTH * 3))
    pygame.draw.rect(screen, black, (x + AMIGA_BORDER_WIDTH * 3, y + AMIGA_BORDER_WIDTH + AMIGA_BORDER_HEIGHT * 2, AMIGA_BORDER_WIDTH, AMIGA_BORDER_WIDTH))

    # up button
    pygame.draw.rect(screen, black, (
        x + w - AMIGA_BORDER_WIDTH * 6 - AMIGA_BORDER_HEIGHT,
        y + AMIGA_BORDER_HEIGHT,
        AMIGA_BORDER_WIDTH * 3 + AMIGA_BORDER_HEIGHT,
        AMIGA_BORDER_WIDTH * 2 + AMIGA_BORDER_HEIGHT * 2))
    pygame.draw.rect(screen, background, (
        x + w - AMIGA_BORDER_WIDTH * 4 - AMIGA_BORDER_HEIGHT,
        y + AMIGA_BORDER_HEIGHT * 2,
        AMIGA_BORDER_WIDTH * 3 + AMIGA_BORDER_HEIGHT,
        AMIGA_BORDER_WIDTH * 2 + AMIGA_BORDER_HEIGHT * 3))
    pygame.draw.rect(screen, foreground, (
        x + w - AMIGA_BORDER_WIDTH * 3 - AMIGA_BORDER_HEIGHT,
        y + AMIGA_BORDER_HEIGHT * 3,
        AMIGA_BORDER_WIDTH + AMIGA_BORDER_HEIGHT,
        AMIGA_BORDER_WIDTH * 2 + AMIGA_BORDER_HEIGHT))

    # divider
    pygame.draw.rect(screen, background, (
        x + w - AMIGA_BORDER_WIDTH * 8 - AMIGA_BORDER_HEIGHT,
        y,
        AMIGA_BORDER_WIDTH,
        AMIGA_HEADER_HEIGHT - AMIGA_BORDER_HEIGHT))

    # down button
    tx = x + w - AMIGA_BORDER_WIDTH * 8 - AMIGA_BORDER_HEIGHT
    pygame.draw.rect(screen, background, (
        tx - AMIGA_BORDER_WIDTH * 6 - AMIGA_BORDER_HEIGHT,
        y + AMIGA_BORDER_HEIGHT,
        AMIGA_BORDER_WIDTH * 3 + AMIGA_BORDER_HEIGHT,
        AMIGA_BORDER_WIDTH * 2 + AMIGA_BORDER_HEIGHT * 2))
    pygame.draw.rect(screen, foreground, (
        tx - AMIGA_BORDER_WIDTH * 5 - AMIGA_BORDER_HEIGHT,
        y + AMIGA_BORDER_HEIGHT * 2,
        AMIGA_BORDER_WIDTH + AMIGA_BORDER_HEIGHT,
        AMIGA_BORDER_WIDTH * 2))
    pygame.draw.rect(screen, black, (
        tx - AMIGA_BORDER_WIDTH * 4 - AMIGA_BORDER_HEIGHT,
        y + AMIGA_BORDER_HEIGHT * 2,
        AMIGA_BORDER_WIDTH * 3 + AMIGA_BORDER_HEIGHT,
        AMIGA_BORDER_WIDTH * 2 + AMIGA_BORDER_HEIGHT * 3))

    # divider
    pygame.draw.rect(screen, background, (
        tx - AMIGA_BORDER_WIDTH * 8 - AMIGA_BORDER_HEIGHT,
        y,
        AMIGA_BORDER_WIDTH,
        AMIGA_HEADER_HEIGHT - AMIGA_BORDER_HEIGHT))

    text_width = 200

    tx = tx - AMIGA_BORDER_WIDTH * 9 - AMIGA_BORDER_HEIGHT * 2
    sx = x + AMIGA_BORDER_WIDTH * 8 + AMIGA_BORDER_HEIGHT
    pygame.draw.rect(screen, background, (
        sx + text_width,
        y + AMIGA_BORDER_HEIGHT * 2,
        tx - sx - text_width,
        AMIGA_BORDER_HEIGHT * 2))
    pygame.draw.rect(screen, background, (
        sx + text_width,
        y + AMIGA_BORDER_HEIGHT * 6,
        tx - sx - text_width,
        AMIGA_BORDER_HEIGHT * 2))


class Window:
    def __init__(self, x: int, y: int, width: int, height: int):
        self.x = x
        self.y = y
        self.width = width
        self.height = height
        self.close_button = pygame.Rect(0, 0, 0, 0)
        self.drag_button = pygame.Rect(0, 0, 0, 0)
        self.to_front_button = pygame.Rect(0, 0, 0, 0)
        self.to_back_button = pygame.Rect(0, 0, 0, 0)
        self.resize_button = pygame.Rect(0, 0, 0, 0)

        self.selected_button = None
        self.mouse_x = 0
        self.mouse_y = 0

        self.minimum_width = AMIGA_BORDER_WIDTH * 30
        self.minimum_height = AMIGA_BORDER_HEIGHT + AMIGA_BORDER_HEIGHT * 30

        self.calc_button_rects()

    def calc_button_rects(self):
        self.close_button.x = self.x + AMIGA_BORDER_WIDTH
        self.close_button.y = self.y + AMIGA_BORDER_HEIGHT
        self.close_button.w = AMIGA_BORDER_WIDTH * 5
        self.close_button.h = AMIGA_BORDER_WIDTH * 3 + AMIGA_BORDER_HEIGHT * 2

        self.drag_button.x = self.x + AMIGA_BORDER_WIDTH * 8
        self.drag_button.y = self.y
        self.drag_button.w = self.width - AMIGA_BORDER_WIDTH * 24 - AMIGA_BORDER_HEIGHT * 2
        self.drag_button.h = self.y + AMIGA_HEADER_HEIGHT

        self.to_back_button.x = self.x + self.width - AMIGA_BORDER_WIDTH * 15 - AMIGA_BORDER_HEIGHT * 2
        self.to_back_button.y = self.y
        self.to_back_button.w = AMIGA_BORDER_WIDTH * 7 - AMIGA_BORDER_HEIGHT
        self.to_back_button.h = self.y + AMIGA_HEADER_HEIGHT

        self.to_front_button.x = self.x + self.width - AMIGA_BORDER_WIDTH * 7 - AMIGA_BORDER_HEIGHT * 2
        self.to_front_button.y = self.y
        self.to_front_button.w = AMIGA_BORDER_WIDTH * 7 - AMIGA_BORDER_HEIGHT
        self.to_front_button.h = self.y + AMIGA_HEADER_HEIGHT

        self.resize_button.x = self.x + self.width - AMIGA_BORDER_WIDTH * 6 - AMIGA_BORDER_HEIGHT
        self.resize_button.y = self.y + self.height - AMIGA_BORDER_WIDTH * 4 - AMIGA_BORDER_HEIGHT * 3
        self.resize_button.width = AMIGA_BORDER_WIDTH * 4 + AMIGA_BORDER_HEIGHT
        self.resize_button.height = AMIGA_BORDER_WIDTH * 3 + AMIGA_BORDER_HEIGHT * 3

    def mouse_down(self, x, y):
        if self.close_button.collidepoint(x, y):
            sys.exit()
        elif self.drag_button.collidepoint(x, y):
            self.selected_button = self.drag_button
            self.mouse_x = x
            self.mouse_y = y
        elif self.resize_button.collidepoint(x, y):
            self.selected_button = self.resize_button
            self.mouse_x = x
            self.mouse_y = y

    def mouse_up(self, x, y):
        self.selected_button = None

    def mouse_move(self, x, y):
        if self.selected_button is not None:
            if self.selected_button == self.drag_button:
                self.x = self.x + (x - self.mouse_x)
                self.y = self.y + (y - self.mouse_y)
                self.calc_button_rects()
                self.mouse_x = x
                self.mouse_y = y
            elif self.selected_button == self.resize_button:
                self.width = self.width + (x - self.mouse_x)
                self.height = self.height + (y - self.mouse_y)
                if self.width < self.minimum_width:
                    self.width = self.minimum_width
                if self.height < self.minimum_height:
                    self.height = self.minimum_height

                self.calc_button_rects()
                self.mouse_x = x
                self.mouse_y = y


if __name__ == '__main__':
    foreground_colour = (255, 255, 255)
    background_colour = (0, 0, 255)
    black_colour = (0, 0, 0)

    window = Window(100, 100, 600, 300)

    while True:
        pygame.event.pump()
        keys = pygame.key.get_pressed()

        for event in pygame.event.get():
            if event.type == QUIT:
                pygame.quit()
                sys.exit()
            elif event.type == MOUSEBUTTONDOWN:
                x = event.pos[0]
                y = event.pos[1]
                window.mouse_down(x, y)
            elif event.type == MOUSEBUTTONUP:
                x = event.pos[0]
                y = event.pos[1]
                window.mouse_up(x, y)
            elif event.type == MOUSEMOTION:
                x = event.pos[0]
                y = event.pos[1]
                window.mouse_move(x, y)


        font = pygame.font.Font(None, 14)

        screen.fill(background_colour)

        draw_amiga_window(screen, foreground_colour, background_colour, black_colour,
                          window.x, window.y, window.width, window.height)

        pygame.display.flip()
        pygame.display.update()

        fpsClock.tick(FPS)
