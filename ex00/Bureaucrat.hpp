/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Bureaucrat.hpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lfiorell <lfiorell@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/26 15:58:57 by lfiorell          #+#    #+#             */
/*   Updated: 2026/03/30 15:19:29 by lfiorell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <stdexcept>
#include <string>

class Bureaucrat {
 public:
  Bureaucrat();
  Bureaucrat(const std::string& name, int grade);
  ~Bureaucrat();

  Bureaucrat(const Bureaucrat& other);
  Bureaucrat& operator=(const Bureaucrat& other);

  class GradeTooHighException : public std::exception {
   public:
    const char* what() const throw();
  };

  class GradeTooLowException : public std::exception {
   public:
    const char* what() const throw();
  };

  // Getters
  const std::string& getName() const;
  int getGrade() const;

 private:
  const std::string name;
  int grade;
  static const int maxGrade = 1;
  static const int minGrade = 150;
};