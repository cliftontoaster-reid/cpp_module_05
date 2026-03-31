/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lfiorell <lfiorell@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/26 15:58:52 by lfiorell          #+#    #+#             */
/*   Updated: 2026/03/30 15:26:56 by lfiorell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>

#include "Bureaucrat.hpp"

int main() {
  const char* K_BLUE = "\033[1;34m";
  const char* K_GREEN = "\033[1;32m";
  const char* K_RED = "\033[1;31m";
  const char* K_RESET = "\033[0m";

  std::cout << K_BLUE << "=== Bureaucrat tests ===" << K_RESET << std::endl;

  try {
    std::cout << K_BLUE << "-- Default construction --" << K_RESET << std::endl;
    Bureaucrat guy = Bureaucrat();
    std::cout << K_GREEN << "OK:" << K_RESET << " " << guy.getName()
              << " has grade " << guy.getGrade() << std::endl;
  } catch (const std::exception& e) {
    std::cerr << K_RED << "ERROR:" << K_RESET << " " << e.what() << std::endl;
  }

  try {
    std::cout << K_BLUE << "-- Valid construction --" << K_RESET << std::endl;
    Bureaucrat bob("Hermes Conrad", 34);
    std::cout << K_GREEN << "OK:" << K_RESET << " " << bob.getName()
              << " has grade " << bob.getGrade() << std::endl;
  } catch (const std::exception& e) {
    std::cerr << K_RED << "ERROR:" << K_RESET << " " << e.what() << std::endl;
  }

  try {
    std::cout << K_BLUE << "-- Too low grade (2500) --" << K_RESET << std::endl;
    Bureaucrat alice("Dream", 2500);
    std::cout << K_GREEN << "OK:" << K_RESET << " " << alice.getName()
              << " has grade " << alice.getGrade() << std::endl;
  } catch (const std::exception& e) {
    std::cerr << K_RED << "ERROR (Dream):" << K_RESET
              << " grade invalid because " << e.what() << std::endl;
  }

  try {
    std::cout << K_BLUE << "-- Too high grade (-2000000) --" << K_RESET
              << std::endl;
    Bureaucrat charlie("Allmighty Banana", -2000000);
    std::cout << K_GREEN << "OK:" << K_RESET << " " << charlie.getName()
              << " has grade " << charlie.getGrade() << std::endl;
  } catch (const std::exception& e) {
    std::cerr << K_RED << "ERROR (Allmighty Banana):" << K_RESET
              << " grade invalid because " << e.what() << std::endl;
  }
}