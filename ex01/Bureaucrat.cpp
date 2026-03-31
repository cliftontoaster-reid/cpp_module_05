/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Bureaucrat.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lfiorell <lfiorell@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/26 15:58:59 by lfiorell          #+#    #+#             */
/*   Updated: 2026/03/30 15:09:06 by lfiorell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Bureaucrat.hpp"

#include "Form.hpp"

// Constructors / Destructor
Bureaucrat::Bureaucrat() : name("Number 1.0"), grade(1) {}

Bureaucrat::Bureaucrat(const std::string& name, int grade)
    : name(name), grade(grade) {
  if (grade < maxGrade) {
    throw GradeTooHighException();
  } else if (grade > minGrade) {
    throw GradeTooLowException();
  }
}

Bureaucrat::~Bureaucrat() {}

// Copy / Move
Bureaucrat::Bureaucrat(const Bureaucrat& other) { *this = other; }

Bureaucrat& Bureaucrat::operator=(const Bureaucrat& other) {
  if (this != &other) {
    grade = other.grade;
  }
  return *this;
}

// Getters
const std::string& Bureaucrat::getName() const { return name; }
int Bureaucrat::getGrade() const { return grade; }

// Exceptions
const char* Bureaucrat::GradeTooHighException::what() const throw() {
  return "Grade is too high";
}

const char* Bureaucrat::GradeTooLowException::what() const throw() {
  return "Grade is too low";
}

bool Bureaucrat::signForm(Form& form) const {
  form.beSigned(*this);
  return true;
}
