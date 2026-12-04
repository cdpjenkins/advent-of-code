use std::ops::Index;
use crate::utils::vector2d::Vector2D;

#[derive(Clone, Eq, PartialEq)]
pub struct Grid<T> {
    pub width: i32,
    pub height: i32,
    pub elements: Vec<Vec<T>>
}

impl Grid<u8> {
    #[must_use]
    pub fn parse(input: &str) -> Self {
        let elements: Vec<Vec<u8>> = input.lines().map(|line| line.as_bytes().to_vec()).collect();

        let width = elements[0].len() as i32;
        let height = elements.len() as i32;

        Self { width, height, elements }
    }
}

impl<T> Index<&Vector2D> for Grid<T> {
    type Output = T;

    fn index(&self, pos: &Vector2D) -> &T {
        &self.elements[pos.y as usize][pos.x as usize]
    }
}