/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   AForm.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lfiorell <lfiorell@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/27 15:10:33 by lfiorell          #+#    #+#             */
/*   Updated: 2026/03/30 16:24:11 by lfiorell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "AForm.hpp"

#include "Bureaucrat.hpp"

AForm::AForm()
    : gradeToSign(1),
      gradeToExecute(1),
      isSigned(false),
      name("Default AForm"),
      target("") {}

AForm::AForm(const std::string& name, int gradeToSign, int gradeToExecute,
             const std::string& target)
    : gradeToSign(gradeToSign),
      gradeToExecute(gradeToExecute),
      isSigned(false),
      name(name),
      target(target) {
  if (gradeToSign < Bureaucrat::maxGrade ||
      gradeToExecute < Bureaucrat::maxGrade) {
    throw GradeTooLowException();
  } else if (gradeToSign > Bureaucrat::minGrade ||
             gradeToExecute > Bureaucrat::minGrade) {
    throw GradeTooLowException();
  }
}

AForm::~AForm() {}

AForm::AForm(const AForm& other)
    : gradeToSign(other.gradeToSign),
      gradeToExecute(other.gradeToExecute),
      isSigned(other.isSigned),
      name(other.name),
      target(other.target) {}

AForm& AForm::operator=(const AForm& other) {
  if (this != &other) {
    isSigned = other.isSigned;
  }
  return *this;
}

const char* AForm::GradeTooLowException::what() const throw() {
  return "Grade is too low";
}

void AForm::beSigned(const Bureaucrat& bureaucrat) {
  if (bureaucrat.getGrade() > gradeToSign) {
    throw GradeTooLowException();
  }
  isSigned = true;
}

const std::string& AForm::getName() const { return name; }
const std::string& AForm::getTarget() const { return target; }

bool AForm::getIsSigned() const { return isSigned; }

int AForm::getGradeToSign() const { return gradeToSign; }

int AForm::getGradeToExecute() const { return gradeToExecute; }
