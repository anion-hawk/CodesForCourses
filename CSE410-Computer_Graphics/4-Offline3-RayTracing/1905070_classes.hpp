#ifndef __RAYTRACING_HPP__
#define __RAYTRACING_HPP__

#include <bits/stdc++.h>
#include "1905070_point.hpp"
#include "1905070_camera.hpp"
#include "1905070_shapes.hpp"
#include "1905070_lighting.hpp"
#include "bitmap_image.hpp"

#ifdef __linux__
#include <GL/glut.h>
#elif WIN32
#include <glut.h>
#include <windows.h>
#endif

using namespace std;

class Scene
{
private:
	vector<Object *> objects;
	vector<PointLight *> pointLights;
	vector<SpotLight *> spotLights;
	CameraGL camera;
	int recursion_level;
	int image_count = 0;
	int window_width, window_height;
	int image_width, image_height;
	double z_near, z_far;
	double fov;

	int find_intersecting_object(Ray ray, int self = -1)
	{
		double t, t_min = z_far;
		int object_index = -1;
		for (int i = 0; i < objects.size(); i++)
		{
			t = objects[i]->intersect(ray);
			if (t > 0 && t < t_min && i != self)
			{
				t_min = t;
				object_index = i;
			}
		}
		return object_index;
	}

public:
	Scene()
	{
		recursion_level = 3;
		window_width = 800;
		window_height = 800;
		image_width = 800;
		image_height = 800;
	}

	Scene(CameraGL camera) { this->camera = camera; }

	~Scene()
	{
		for (int i = 0; i < objects.size(); i++)
			delete objects[i];
		for (int i = 0; i < pointLights.size(); i++)
			delete pointLights[i];
		for (int i = 0; i < spotLights.size(); i++)
			delete spotLights[i];
	}

	void setWindowDimensions(int width, int height)
	{
		window_width = width;
		window_height = height;
	}

	void setImageDimensions(int width, int height)
	{
		image_width = width;
		image_height = height;
	}

	void setPerspective(double fov, double z_near, double z_far)
	{
		this->fov = fov;
		this->z_near = z_near;
		this->z_far = z_far;
	}

	int getRecursionLevel() const { return recursion_level; }

	void setRecursionLevel(int recursion_level) { this->recursion_level = recursion_level; }

	void addObject(Object *object) { objects.push_back(object); }

	void addPointLight(PointLight *pointLight) { pointLights.push_back(pointLight); }

	void addSpotLight(SpotLight *spotLight) { spotLights.push_back(spotLight); }

	void setCamera(const CameraGL &camera) { this->camera = camera; }

	void print_objects()
	{
		for (int i = 0; i < objects.size(); i++)
		{
			cout << "Object " << i << endl;
			objects[i]->print();
			cout << endl;
		}
	}

	void draw_objects()
	{
		for (int i = 0; i < objects.size(); i++)
			objects[i]->draw();
		for (int i = 0; i < pointLights.size(); i++)
			pointLights[i]->draw();
		for (int i = 0; i < spotLights.size(); i++)
			spotLights[i]->draw();
	}

	void capture()
	{
		bitmap_image image(image_width, image_height);

		double planeDistance = 0.5 * window_width / tan(0.5 * fov * M_PI / 180);
		Point topLeft = camera.getEye() +
						camera.getLook() * planeDistance -
						camera.getRight() * (window_width * 0.5) +
						camera.getUpDirection() * (window_height * 0.5);

		double du = window_width / image_width;
		double dv = window_height / image_height;

		topLeft = topLeft +
				  camera.getRight() * (0.5 * du) -
				  camera.getUpDirection() * (0.5 * dv);

		double t, t_min;
		int object_index;
		for (int i = 0; i < image_width; i++)
		{
			for (int j = 0; j < image_height; j++)
			{
				t_min = z_far;
				Point pixel = topLeft +
							  camera.getRight() * (i * du) -
							  camera.getUpDirection() * (j * dv);
				Point direction = pixel - camera.getEye();
				Ray ray(camera.getEye(), direction.normalize());

				object_index = find_intersecting_object(ray);
				if (object_index == -1)
					continue;

				vector<double> color = calculate_color(ray, object_index);
				image.set_pixel(i, j, color[0] * 255, color[1] * 255, color[2] * 255);
			}
		}
		image.save_image("out/Output_1" + to_string(++image_count) + ".bmp");
		cout << "Image captured" << endl;
	}

	vector<double> calculate_color(Ray ray, int object_index, int recursion = 0)
	{
		double t = objects[object_index]->intersect(ray);
		if (t == z_far)
			return {0, 0, 0};

		vector<double> color = {0, 0, 0};
		Point intersection = ray.getPoint(t);
		Point normal = objects[object_index]->getNormal(intersection);

		// ambient light
		vector<double> ambient = objects[object_index]->getColor(intersection);
		for (int i = 0; i < 3; i++)
			color[i] += ambient[i] * objects[object_index]->getAmbient();

		if (color[0] == 0 && color[1] == 0 && color[2] == 0)
			return color;

		double diffuse = objects[object_index]->getDiffuse();
		double specular = objects[object_index]->getSpecular();
		double reflection = objects[object_index]->getReflection();
		int shine = objects[object_index]->getShine();

		// point lights
		for (int i = 0; i < pointLights.size(); i++)
		{
			PointLight *light = pointLights[i];
			Point direction = (light->getPosition() - intersection).normalize();
			Ray shadow_ray(intersection, direction);
			int shadow_object_index = find_intersecting_object(shadow_ray, object_index);
			if (shadow_object_index != -1)
				continue;

			// diffuse component
			double dot_product = direction.dot(normal);
			dot_product = max(0.0, dot_product);
			for (int i = 0; i < 3; i++)
				color[i] += diffuse * dot_product * light->getColor()[i];

			// specular component
			Point reflection = (normal * 2 * dot_product - direction).normalize();
			Point view = (ray.getDirection() * -1).normalize();
			double cos_angle = reflection.dot(view);
			cos_angle = max(0.0, cos_angle);
			cos_angle = pow(cos_angle, shine);
			for (int i = 0; i < 3; i++)
				color[i] += specular * cos_angle * light->getColor()[i];
		}

		// spot lights
		for (int i = 0; i < spotLights.size(); i++)
		{
			SpotLight *light = spotLights[i];
			Point direction = (light->getPosition() - intersection).normalize();
			Ray shadow_ray(intersection, direction);
			int shadow_object_index = find_intersecting_object(shadow_ray, object_index);
			if (shadow_object_index != -1)
				continue;

			double cos_cutoff = cos(light->getCutoff() * M_PI / 180);
			double cos_angle = (direction * -1).dot(light->getDirection());
			if (cos_angle > cos_cutoff)
				continue;

			// diffuse component
			double dot_product = direction.dot(normal);
			dot_product = max(0.0, dot_product);
			for (int i = 0; i < 3; i++)
				color[i] += diffuse * dot_product * light->getColor()[i];

			// specular component
			Point reflection = (normal * 2 * dot_product - direction).normalize();
			Point view = (ray.getDirection() * -1).normalize();
			cos_angle = reflection.dot(view);
			cos_angle = max(0.0, cos_angle);
			cos_angle = pow(cos_angle, shine);
			for (int i = 0; i < 3; i++)
				color[i] += specular * cos_angle * light->getColor()[i];
		}

		// reflection
		if (recursion < recursion_level)
		{
			Point r = (ray.getDirection() - normal * 2 * ray.getDirection().dot(normal)).normalize();
			Ray reflection_ray(intersection, r);
			int reflection_object_index = find_intersecting_object(reflection_ray, object_index);
			if (reflection_object_index != -1)
			{
				vector<double> reflection_color = calculate_color(reflection_ray, reflection_object_index, recursion + 1);
				for (int i = 0; i < 3; i++)
					color[i] += reflection_color[i] * reflection;
			}
		}
		double max_color = 1;
		for (int i = 0; i < 3; i++)
			if (color[i] > max_color)
				max_color = color[i];
		if (max_color > 1)
			for (int i = 0; i < 3; i++)
				color[i] /= max_color;
		return color;
	}
};

#endif // __RAYTRACING_HPP__