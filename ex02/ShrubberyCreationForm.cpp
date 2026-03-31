/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ShrubberyCreationForm.cpp                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lfiorell <lfiorell@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 16:23:33 by lfiorell          #+#    #+#             */
/*   Updated: 2026/03/31 12:16:01 by lfiorell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ShrubberyCreationForm.hpp"

#include <cmath>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iostream>

const double kPi = 3.14159265358979323846;

void putChar(std::string& canvas, int width, int height, int x, int y, char c) {
  if (x < 0 || x >= width || y < 0 || y >= height) {
    return;
  }
  canvas[y * (width + 1) + x] = c;
}

void drawSegment(std::string& canvas, int width, int height, double startX,
                 double startY, double endX, double endY) {
  double dx = endX - startX;
  double dy = endY - startY;
  int steps = static_cast<int>(std::fabs(dx) > std::fabs(dy) ? std::fabs(dx)
                                                             : std::fabs(dy));

  if (steps < 1) {
    steps = 1;
  }

  char brush = '|';
  if (std::fabs(dx) > std::fabs(dy) * 0.35) {
    brush = (dx < 0.0) ? '/' : '\\';
  }

  for (int i = 0; i <= steps; ++i) {
    double t = static_cast<double>(i) / static_cast<double>(steps);
    int x = static_cast<int>(std::floor(startX + dx * t + 0.5));
    int y = static_cast<int>(std::floor(startY + dy * t + 0.5));
    putChar(canvas, width, height, x, y, brush);
  }
}

void drawFractalBranch(std::string& canvas, int width, int height,
                       double startX, double startY, double length,
                       double angle, int depth) {
  if (depth <= 0 || length < 1.0) {
    return;
  }

  double endX = startX + std::cos(angle) * length;
  double endY = startY - std::sin(angle) * length;
  drawSegment(canvas, width, height, startX, startY, endX, endY);

  // Spawn children before the tip so branching starts a little earlier.
  double splitAt = 0.78;
  double splitX = startX + (endX - startX) * splitAt;
  double splitY = startY + (endY - startY) * splitAt;

  double nextLength = length * 0.67;
  double wideSpread = kPi / 5.5;
  double narrowSpread = kPi / 12.0;
  drawFractalBranch(canvas, width, height, splitX, splitY, nextLength,
                    angle + wideSpread, depth - 1);
  drawFractalBranch(canvas, width, height, splitX, splitY, nextLength,
                    angle - wideSpread, depth - 1);
  drawFractalBranch(canvas, width, height, splitX, splitY, nextLength,
                    angle + narrowSpread, depth - 1);
  drawFractalBranch(canvas, width, height, splitX, splitY, nextLength,
                    angle - narrowSpread, depth - 1);
}

void shiftCanvasUp(std::string& canvas, int size) {
  int firstNonEmptyRow = 0;
  while (firstNonEmptyRow < size) {
    bool isEmpty = true;
    for (int col = 0; col < size; ++col) {
      if (canvas[firstNonEmptyRow * (size + 1) + col] != ' ') {
        isEmpty = false;
        break;
      }
    }
    if (!isEmpty) {
      break;
    }
    ++firstNonEmptyRow;
  }

  if (firstNonEmptyRow <= 0 || firstNonEmptyRow >= size) {
    return;
  }

  int remainingRows = size - firstNonEmptyRow;
  for (int row = 0; row < remainingRows; ++row) {
    for (int col = 0; col < size; ++col) {
      canvas[row * (size + 1) + col] =
          canvas[(row + firstNonEmptyRow) * (size + 1) + col];
    }
  }

  for (int row = remainingRows; row < size; ++row) {
    for (int col = 0; col < size; ++col) {
      canvas[row * (size + 1) + col] = ' ';
    }
  }
}

std::string generateTree(int size) {
  if (size <= 0) {
    return "";
  }

  std::string canvas;
  for (int row = 0; row < size; ++row) {
    canvas += std::string(size, ' ');
    if (row + 1 < size) {
      canvas += '\n';
    }
  }

  int depth = 0;
  int scale = size;
  while (scale > 2 && depth < 10) {
    scale /= 2;
    ++depth;
  }
  if (depth < 3) {
    depth = 3;
  }

  const double ratio = 0.67;
  double geomSum = 0.0;
  for (int i = 0; i < depth; ++i) {
    geomSum += std::pow(ratio, static_cast<double>(i));
  }

  // 0.93 approximates average vertical projection of alternating branch angles.
  double baseLength = static_cast<double>(size - 1) / (geomSum * 0.93);
  if (baseLength < 2.0) {
    baseLength = 2.0;
  }

  drawFractalBranch(canvas, size, size, static_cast<double>(size) / 2.0,
                    static_cast<double>(size - 1), baseLength, kPi / 2.0,
                    depth);

  shiftCanvasUp(canvas, size);
  return canvas;
}

ShrubberyCreationForm::ShrubberyCreationForm(const std::string& target)
    : AForm("Shrubbery Creation Form", 145, 137, target) {}

ShrubberyCreationForm::~ShrubberyCreationForm() {}

void ShrubberyCreationForm::execute(Bureaucrat const& executor) const {
  if (!getIsSigned()) {
    throw AForm::GradeTooLowException();
  }
  if (executor.getGrade() > getGradeToExecute()) {
    throw AForm::GradeTooLowException();
  }

  std::string filename = getTarget() + "_shrubbery";
  std::ofstream ofs(filename.c_str());
  if (!ofs) {
    std::cerr << "Error: Could not create file " << filename << std::endl;
    return;
  }

  srand(static_cast<unsigned int>(time(NULL)));
  int treeSize = 101 + rand() % 66;  // Tree size between 101 and 166
  treeSize = treeSize & 2 ? treeSize + 11
                          : treeSize;  // Make size odd for better symmetry

  ofs << generateTree(treeSize);
  ofs.close();

  std::cout << getName() << ": Created file " << filename
            << " with a shrubbery tree of size " << treeSize << "."
            << std::endl;
}
