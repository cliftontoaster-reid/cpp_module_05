/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lfiorell <lfiorell@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/26 15:58:52 by lfiorell          #+#    #+#             */
/*   Updated: 2026/03/30 15:22:06 by lfiorell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>

#include "Bureaucrat.hpp"
#include "Form.hpp"

int main() {
  Bureaucrat bob("Hermes Conrad", 34);
  const char* K_BLUE = "\033[1;34m";
  const char* K_GREEN = "\033[1;32m";
  const char* K_RED = "\033[1;31m";
  const char* K_RESET = "\033[0m";

  try {
    Form permit("Permit", 50, 50);
    std::cout << K_BLUE << "== Attempting to sign: " << permit.getName()
              << " ==" << K_RESET << std::endl;
    std::cout << "Before: signed=" << (permit.getIsSigned() ? "yes" : "no")
              << ", required=" << permit.getGradeToSign() << std::endl;
    if (bob.signForm(permit)) {
      std::cout << K_GREEN << "SUCCESS:" << K_RESET << " " << bob.getName()
                << " signed " << permit.getName() << std::endl;
    }
  } catch (const std::exception& e) {
    std::cerr << K_RED << "ERROR:" << K_RESET << " " << bob.getName()
              << " couldn't sign " << "Permit" << " because: " << e.what()
              << std::endl;
    return 1;
  }

  try {
    Form topSecret("Top Secret", 1, 1);
    std::cout << K_BLUE << "== Attempting to sign: " << topSecret.getName()
              << " ==" << K_RESET << std::endl;
    std::cout << "Before: signed=" << (topSecret.getIsSigned() ? "yes" : "no")
              << ", required=" << topSecret.getGradeToSign() << std::endl;
    if (bob.signForm(topSecret)) {
      std::cout << K_GREEN << "SUCCESS:" << K_RESET << " " << bob.getName()
                << " signed " << topSecret.getName() << std::endl;
    }
  } catch (const std::exception& e) {
    std::cerr << K_RED << "ERROR:" << K_RESET << " " << bob.getName()
              << " couldn't sign " << "Top Secret" << " because: " << e.what()
              << std::endl;
    return 1;
  }
  return 0;
}
