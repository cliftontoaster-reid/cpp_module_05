/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lfiorell <lfiorell@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/26 15:58:52 by lfiorell          #+#    #+#             */
/*   Updated: 2026/03/31 11:56:49 by lfiorell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>

#include "Bureaucrat.hpp"
#include "PresidentialPardonForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "ShrubberyCreationForm.hpp"

int main() {
  Bureaucrat bob("Hermes Conrad", 34);
  try {
    ShrubberyCreationForm shrubbery("garden");
    bob.signForm(shrubbery);
    shrubbery.execute(bob);

    RobotomyRequestForm robotomy("Bender");
    bob.signForm(robotomy);
    robotomy.execute(bob);

    PresidentialPardonForm pardon("Zaphod");
    bob.signForm(pardon);
    pardon.execute(bob);

  } catch (const std::exception& e) {
    std::cerr << "ERROR: " << e.what() << std::endl;
    return 1;
  }

  return 0;
}
